#include "dcpdisplaylangconf.h"
#include "message.h"
#include "regionconfreader.h"
#include <MGConfItem>
#include <MLocale>
#include <QDebug>
#include <QDir>
#include <QFile>
#include <QMap>
#include <QRegExp>
#include <QTextStream>
#include <QVariant>
#include <errno.h>
#include <stdio.h>
#include <string.h>

static const QString keyDir("/meegotouch/i18n");
static const QString languageKey("/meegotouch/i18n/language");
static const QString userRegionKey("/meegotouch/i18n/userselectedregion");
static const QString userNumberKey("/meegotouch/i18n/userselectednumberformat");
static const QString languagesDir("/etc/meego-supported-languages");
// Read by the start-up scripts
static const QString languageFile("/var/lib/duicontrolpanel-displaylanguageapplet/lang");

//! The keys in keyDir that follow the region.
const char *RegionKeys[] = {
    "region",
    "lc_monetary",
    "lc_collate",
    "lc_time",
    "lc_numeric",
    0
};

class DcpDisplayLangConfPrivate    // sizeof 0xc
{
public:
    DcpDisplayLangConfPrivate();
    ~DcpDisplayLangConfPrivate();

    QStringList defaultLanguages();
    QStringList availableDisplayLanguages();
    QString displayLanguage();
    void setDisplayLanguage(QString language);
    bool isLanguagesSet();

    void updateRegionFormat(const QString &language);
    void setRegionFormat(const QString &region);
    //! The default region of a language
    QString getNewRegionId(const QString &language);

    static QString fullName(const QString &language);
    static DcpDisplayLangConf::ScriptClass scriptClass(const QString &language = QString());

    void *unused;                   // 0x0
    MGConfItem *languageItem;       // 0x4
    QString unusedString;           // 0x8
};

DcpDisplayLangConf *DcpDisplayLangConf::sm_Instance = 0;

DcpDisplayLangConfPrivate::DcpDisplayLangConfPrivate() :
    languageItem(new MGConfItem(languageKey))
{
    DCP_FUNC_START
    DCP_FUNC_END
}

DcpDisplayLangConfPrivate::~DcpDisplayLangConfPrivate()
{
    DCP_FUNC_START
    delete languageItem;
    DCP_FUNC_END
}

DcpDisplayLangConf::DcpDisplayLangConf() :
    d_ptr(new DcpDisplayLangConfPrivate)
{
    DCP_FUNC_START
    connect(d_ptr->languageItem, SIGNAL(valueChanged()), this, SIGNAL(displayLanguageChanged()));
    DCP_FUNC_END
}

void DcpDisplayLangConfPrivate::setDisplayLanguage(QString language)
{
    QString lang = language;
    languageItem->set(lang);

    QFile file(languageFile + ".new");
    if (file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QTextStream stream(&file);
        stream << language << "\n";
        file.close();
        if (rename(file.fileName().toUtf8().data(), languageFile.toUtf8().data())) {
            qWarning("updating %s failed: %s", qPrintable(languageFile), strerror(errno));
        }
    } else {
        qWarning("updating %s failed (not able to create a temporary file)", qPrintable(languageFile));
    }
    updateRegionFormat(language);
    DCP_FUNC_END
}

void DcpDisplayLangConfPrivate::updateRegionFormat(const QString &language)
{
    MGConfItem userRegionItem(userRegionKey);
    MGConfItem userNumberItem(userNumberKey);
    bool regionSelected = userRegionItem.value().toBool();
    bool numberSelected = userNumberItem.value(false).toBool();
    QString numeric;
    QString monetary;
    MGConfItem numericItem("/meegotouch/i18n/lc_numeric");
    numeric = numericItem.value().toString();
    monetary = MGConfItem("/meegotouch/i18n/lc_monetary").value().toString();

    QString region;
    if (regionSelected && !numberSelected && numeric != monetary) {
        region = getNewRegionId(language);
        if (region.startsWith("ar")) {
            numericItem.set(monetary);
        }
    }
    if (!userRegionItem.value().toBool()) {
        if (region.isEmpty()) {
            region = getNewRegionId(language);
        }
        if (region.isEmpty()) {
            return;
        }
        setRegionFormat(region);
    }
}

bool DcpDisplayLangConf::isLanguagesSet()
{
    DCP_FUNC_START
    bool isSet = d_ptr->isLanguagesSet();
    DCP_FUNC_END
    return isSet;
}

QString DcpDisplayLangConfPrivate::getNewRegionId(const QString &language)
{
    QString lang = language;
    if (lang == "en_GB") {
        lang = "en";
    }

    QFile file(languagesDir + "/" + lang);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qDebug() << "Unable to open data file???" << languagesDir + language;
        return QString();
    }

    QStringList unused;
    QTextStream stream(&file);
    QString region;
    while (!stream.atEnd()) {
        QString line = stream.readLine();
        QStringList fields = line.split("=", QString::SkipEmptyParts);
#ifndef NON_MATCHING
        if (fields[0].contains("default_region_locale")) {
#else
        if (!fields.isEmpty() && fields[0].contains("default_region_locale")) {
#endif
            fields.removeFirst();
            region = fields.join("=");
            break;
        }
    }

    RegionConfReader reader;
    if (!region.isEmpty()) {
        region = region.simplified();
        if (reader.availableRegions().contains(region)) {
            return region;
        }
        qDebug() << "Default region not supported";
    }

    if (lang == "en") {
        lang = "en_GB";
    } else if (language == "es_419") {
        // There is no region with the same name
    } else {
        foreach (QString id, reader.availableRegions()) {
            if (language == id) {
                lang = id;
                break;
            }
            if (id.startsWith(language + "_")
                && (lang.isEmpty() || language + "_" + language.toUpper() == id)) {
                lang = id;
            }
        }
    }

    if (!lang.isEmpty()) {
        return lang;
    }
    qWarning() << "couldnt find a suitable region for " << language;
    return QString();
}

void DcpDisplayLangConf::setDisplayLanguage(QString language)
{
    DCP_FUNC_START
    d_ptr->setDisplayLanguage(language);
    DCP_FUNC_END
}

QStringList DcpDisplayLangConfPrivate::availableDisplayLanguages()
{
    DCP_FUNC_START
    QMap<int, QStringList> languages;
    QDir dir(languagesDir);
    dir.setFilter(QDir::Files | QDir::NoSymLinks | QDir::NoDotAndDotDot);

    foreach (QString file, dir.entryList()) {
        QRegExp expression("^[a-z]+(_\\w+)?$");
        if (!expression.exactMatch(file)) {
            qDebug() << "ignoring" << file;
            continue;
        }
        QString language = file;
        if (language == "en") {
            language = "en_GB";
        }
        int script = scriptClass(language);
        languages[script].append(language);
        qDebug() << "have locale" << language << "script" << script;
    }

    DcpDisplayLangConf::ScriptClass current = scriptClass();
    QStringList result;
    QList<int> scripts;
    scripts.append(current);
    for (int i = 0; i < DcpDisplayLangConf::ScriptClassCount; i++) {
        if (current != i) {
            scripts.append(i);
        }
    }

    foreach (int script, scripts) {
        QMap<QString, QString> sorted;
        foreach (QString language, languages[script]) {
            QString key = fullName(language).toLower();
            qDebug() << "sortkey" << key.toUtf8().toHex();
            key = key.normalized(QString::NormalizationForm_D);
            sorted.insertMulti(key, language);
        }
        foreach (QString language, sorted.values()) {
            result.append(language);
        }
    }
    DCP_FUNC_END
    return result;
}

DcpDisplayLangConf::ScriptClass DcpDisplayLangConfPrivate::scriptClass(const QString &language)
{
    QString script;
    if (language.isNull()) {
        MLocale locale;
        script = locale.script();
        if (script.isEmpty()) {
            script = locale.localeScripts()[0];
        }
    } else {
        script = MLocale::localeScript(language);
    }

    if (script == "Latn") {
        return DcpDisplayLangConf::Latin;
    } else if (script == "Arab") {
        return DcpDisplayLangConf::Arabic;
    } else if (script == "Cyrl") {
        return DcpDisplayLangConf::Cyrillic;
    }
    return DcpDisplayLangConf::Other;
}

DcpDisplayLangConf::ScriptClass DcpDisplayLangConf::scriptClass()
{
    return DcpDisplayLangConfPrivate::scriptClass();
}

QStringList DcpDisplayLangConf::availableDisplayLanguages()
{
    DCP_FUNC_START
    QStringList languages = d_ptr->availableDisplayLanguages();
    DCP_FUNC_END
    return languages;
}

QString DcpDisplayLangConfPrivate::fullName(const QString &language)
{
    DCP_FUNC_START
    if (language.isEmpty()) {
        DCP_FUNC_END
        return language;
    }
    QString lang = language;
    if (lang == "en") {
        lang = "en_GB";
    }
    QString name = MLocale::languageEndonym(lang);
    if (!name.isEmpty()) {
        name[0] = name[0].toUpper();
    }
    DCP_FUNC_END
    return name;
}

QString DcpDisplayLangConf::fullName(const QString &language)
{
    DCP_FUNC_START
    QString name = DcpDisplayLangConfPrivate::fullName(language);
    DCP_FUNC_END
    return name;
}

void DcpDisplayLangConfPrivate::setRegionFormat(const QString &region)
{
    DCP_FUNC_START
    for (const char **key = RegionKeys; *key; key++) {
        MGConfItem item(keyDir + "/" + *key);
        item.set(region);
    }
    DCP_FUNC_END
}

QString DcpDisplayLangConfPrivate::displayLanguage()
{
    DCP_FUNC_START
    QString language = languageItem->value().toString();
    if (language.isEmpty()) {
        MLocale locale;
        language = locale.name();
    }
    DCP_FUNC_END
    return language;
}

QStringList DcpDisplayLangConfPrivate::defaultLanguages()
{
    DCP_FUNC_START
    QStringList languages;
    languages.append("en_GB");
    DCP_FUNC_END
    return languages;
}

bool DcpDisplayLangConfPrivate::isLanguagesSet()
{
    DCP_FUNC_START
    bool isSet = !languageItem->value().toString().isEmpty();
    DCP_FUNC_END
    return isSet;
}

DcpDisplayLangConf *DcpDisplayLangConf::instance()
{
    DCP_FUNC_START
    if (!sm_Instance) {
        sm_Instance = new DcpDisplayLangConf;
    }
    DCP_FUNC_END
    return sm_Instance;
}

DcpDisplayLangConf::~DcpDisplayLangConf()
{
    DCP_FUNC_START
    delete d_ptr;
    d_ptr = 0;
    DCP_FUNC_END
}

QString DcpDisplayLangConf::displayLanguage()
{
    DCP_FUNC_START
    QString language = d_ptr->displayLanguage();
    DCP_FUNC_END
    return language;
}

void DcpDisplayLangConf::freeSingleton()
{
    DCP_FUNC_START
    if (sm_Instance) {
        delete sm_Instance;
        sm_Instance = 0;
    }
    DCP_FUNC_END
}
