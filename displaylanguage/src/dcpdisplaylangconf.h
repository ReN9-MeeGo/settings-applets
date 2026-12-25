#ifndef DCPDISPLAYLANGCONF_H
#define DCPDISPLAYLANGCONF_H

// DRAFT made by tools/genheaders.py. "?" marks a return type that is not known yet.

#include <QObject>
#include <QString>

class DcpDisplayLangConf : public QObject    // sizeof 0xc
{
    Q_OBJECT

public:
    DcpDisplayLangConf();
    virtual ~DcpDisplayLangConf();

signals:
    void displayLanguageChanged();

public:
    void setDisplayLanguage(QString);
    void availableDisplayLanguages();    // ?
    void scriptClass();    // ?
    void fullName(const QString &);    // ?
    void displayLanguage();    // ?
    void isLanguagesSet();    // ?
    void instance();    // ?
    void freeSingleton();    // ?

private:
    // members: see notes
};

class DcpDisplayLangConfPrivate    // sizeof 0xc
{

public:
    DcpDisplayLangConfPrivate();
    ~DcpDisplayLangConfPrivate();

public:
    void setDisplayLanguage(QString);
    void updateRegionFormat(const QString &);    // ?
    void getNewRegionId(const QString &);    // ?
    void availableDisplayLanguages();    // ?
    void scriptClass(const QString &);    // ?
    void fullName(const QString &);    // ?
    void setRegionFormat(const QString &);
    void displayLanguage();    // ?
    void defaultLanguages();    // ?
    void isLanguagesSet();    // ?

private:
    // members: see notes
};

#endif
