#ifndef SIMPLESHEET_P_H
#define SIMPLESHEET_P_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <QObject>

namespace ConnUi {

class SimpleSheetPrivate : public QObject
{
    Q_OBJECT

public:
    virtual ~SimpleSheetPrivate();

public slots:
    void setStyleNames();
    void disappeared();

private:
    // members: see notes
};

}

#endif
