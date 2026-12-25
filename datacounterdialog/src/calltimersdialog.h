#ifndef CALLTIMERSDIALOG_H
#define CALLTIMERSDIALOG_H

#include <MDialog>

// The call timers in a dialog of their own.
class CallTimersDialog : public MDialog
{
    Q_OBJECT

public:
    CallTimersDialog();
    virtual ~CallTimersDialog() {}

protected:
    virtual void retranslateUi();
};

#endif
