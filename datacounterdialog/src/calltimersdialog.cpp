#include "calltimersdialog.h"

#include "calltimerscontainer.h"
#include "datacounters.h"

CallTimersDialog::CallTimersDialog()
{
    setButtonBoxVisible(false);
    setCentralWidget(new CallTimersContainer(this));
    retranslateUi();
}

void CallTimersDialog::retranslateUi()
{
    setTitle(qtTrId(DataCounters::CallTimersTitle));
}
