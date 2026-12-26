#include "connectivitydialogrequest.h"

namespace ConnUi {

class ConnectivityDialogRequestPrivate
{
public:
    QString method;
    QVariantList arguments;
    QString sender;
    QString responseSignal;
    QVariantList returnArguments;
    ConnectivityDialogRequest::State state;
};

ConnectivityDialogRequest::State ConnectivityDialogRequest::state() const
{
    return d_ptr->state;
}

ConnectivityDialogRequest::ConnectivityDialogRequest(const QString &method, const QVariantList &arguments,
                                                     const QString &sender, QObject *parent)
    : QObject(parent),
      d_ptr(new ConnectivityDialogRequestPrivate)
{
    d_ptr->method = method;
    d_ptr->arguments = arguments;
    d_ptr->sender = sender;
    d_ptr->state = Requested;
}

ConnectivityDialogRequest::~ConnectivityDialogRequest()
{
    delete d_ptr;
    d_ptr = 0;
}

void ConnectivityDialogRequest::setState(State state)
{
    d_ptr->state = state;
}

QString ConnectivityDialogRequest::sender() const
{
    return d_ptr->sender;
}

void ConnectivityDialogRequest::cancel(const QString &reason)
{
    setState(Canceled);
    emit canceled(reason);
}

QVariantList ConnectivityDialogRequest::arguments() const
{
    return d_ptr->arguments;
}

QString ConnectivityDialogRequest::method() const
{
    return d_ptr->method;
}

QString ConnectivityDialogRequest::responseSignal() const
{
    return d_ptr->responseSignal;
}

QVariantList ConnectivityDialogRequest::returnArguments() const
{
    return d_ptr->returnArguments;
}

void ConnectivityDialogRequest::complete(const QString &responseSignal, const QVariantList &arguments)
{
    d_ptr->responseSignal = responseSignal;
    d_ptr->returnArguments = arguments;
    setState(Completed);
    emit completed();
}

}
