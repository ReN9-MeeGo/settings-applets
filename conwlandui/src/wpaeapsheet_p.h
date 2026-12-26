#ifndef WPAEAPSHEET_P_H
#define WPAEAPSHEET_P_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <QObject>
#include <QString>

class MWidget;

namespace ConnUi {

class WpaEapSheet;

class WpaEapSheetPrivate : public QObject    // sizeof 0x38
{
    Q_OBJECT

public:
    explicit WpaEapSheetPrivate(WpaEapSheet *);
    virtual ~WpaEapSheetPrivate();

public slots:
    void propertyChanged(const QString &property);
    void createTypeWidgets();
    void createMethodWidgets();
    void checkCredentials();
    void promptPasswordChanged(bool value);

public:
    void addWidget(MWidget *);    // ?

private:
    // members: see notes
};

}

#endif
