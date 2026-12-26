#include "networkbrief.h"

#include <DcpWidgetTypes>
#include <QDebug>

NetworkBrief::NetworkBrief() :
    DcpBrief()
{
    qDebug() << Q_FUNC_INFO;
}

NetworkBrief::~NetworkBrief()
{
    qDebug() << Q_FUNC_INFO;
}

int NetworkBrief::widgetTypeID() const
{
    qDebug() << Q_FUNC_INFO;
    return DcpWidgetType::Label;
}
