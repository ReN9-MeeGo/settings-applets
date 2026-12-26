#include "datacounterdialog.h"

#include <QDebug>
#include "datacounters.h"
#include "datacounterwidget.h"

DataCounterDialog::DataCounterDialog() :
    m_widget(0)
{
    qDebug() << "!--------------------------" << Q_FUNC_INFO << "--------------------------!";
    m_widget = new DataCounterWidget(false);
    connect(this, SIGNAL(finished(int)), m_widget, SIGNAL(checkValidity()));
    setButtonBoxVisible(false);
    setCentralWidget(m_widget);
    retranslateUi();
}

DataCounterDialog::~DataCounterDialog()
{
    qDebug() << Q_FUNC_INFO;
}

void DataCounterDialog::retranslateUi()
{
    setTitle(qtTrId(DataCounters::DataCounters));
}
