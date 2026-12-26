#ifndef SIMPLEINPUTHANDLER_P_H
#define SIMPLEINPUTHANDLER_P_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <QObject>

namespace ConnUi {

class SimpleInputHandlerPrivate : public QObject
{
    Q_OBJECT

public:
    virtual ~SimpleInputHandlerPrivate();

public slots:
    void createTextEditList();
    void textEditReturnPressed();
    void textEditGainedFocus();
    void textEditTextChanged();

private:
    // members: see notes
};

}

#endif
