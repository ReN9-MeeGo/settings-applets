#ifndef DATACOUNTERDIALOG_H
#define DATACOUNTERDIALOG_H

#include <MDialog>

class DataCounterWidget;

// The data counters in a dialog of their own.
class DataCounterDialog : public MDialog    // sizeof 0x20
{
    Q_OBJECT

public:
    DataCounterDialog();
    virtual ~DataCounterDialog();

protected:
    virtual void retranslateUi();

private:
    DataCounterWidget *m_widget;    // 0x1c
};

#endif
