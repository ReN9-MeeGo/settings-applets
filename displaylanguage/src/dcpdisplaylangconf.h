#ifndef DCPDISPLAYLANGCONF_H
#define DCPDISPLAYLANGCONF_H

#include <QObject>
#include <QStringList>

class DcpDisplayLangConfPrivate;

//! The language of the system and the languages to select from.
class DcpDisplayLangConf : public QObject    // sizeof 0xc
{
    Q_OBJECT

public:
    enum ScriptClass {
        Latin = 0,
        Cyrillic = 1,
        Arabic = 2,
        Other = 3,
        ScriptClassCount
    };

    virtual ~DcpDisplayLangConf();

    static DcpDisplayLangConf *instance();
    static void freeSingleton();

    //! Codes of the languages, those with the script of the current language first
    QStringList availableDisplayLanguages();
    QString displayLanguage();
    void setDisplayLanguage(QString language);
    bool isLanguagesSet();

    //! Name of a language in that language
    static QString fullName(const QString &language);
    //! Script of the current language
    static ScriptClass scriptClass();

signals:
    void displayLanguageChanged();

private:
    DcpDisplayLangConf();

    static DcpDisplayLangConf *sm_Instance;
    DcpDisplayLangConfPrivate *d_ptr;   // 0x8
};

#endif
