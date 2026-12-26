#ifndef SIMPLESHEET_H
#define SIMPLESHEET_H

// PR1.3: setAcceptEnabled() is a slot here, in the SDK header it is not.

#include "connduicommon_export.h"
#include <MSheet>
#include <QString>

class MWindow;
class QGraphicsWidget;

namespace ConnUi {

class SimpleSheetPrivate;

class CONNDUICOMMON_EXPORT SimpleSheet : public MSheet
{
    Q_OBJECT
    Q_PROPERTY(QString title READ title WRITE setTitle)
    Q_PROPERTY(QString acceptLabel READ acceptLabel WRITE setAcceptLabel)
    Q_PROPERTY(QString rejectLabel READ rejectLabel WRITE setRejectLabel)
    Q_PROPERTY(bool progressIndicatorVisible READ isProgressIndicatorVisible WRITE setProgressIndicatorVisible)
    Q_PROPERTY(bool acceptEnabled READ isAcceptEnabled WRITE setAcceptEnabled)

public:
    SimpleSheet();
    virtual ~SimpleSheet();

signals:
    void accepted();
    void rejected();
    void finished(bool accepted);

public slots:
    void setAcceptEnabled(bool enabled);
    virtual void accept();
    virtual void reject();
    virtual void done(bool accepted);
    bool exec(MWindow *window = 0);

public:
    void setAcceptLabel(const QString &label);
    void setRejectLabel(const QString &label);
    void setProgressIndicatorVisible(bool visible);
    void setTitle(const QString &title);
    void setContent(QGraphicsWidget *content);
    QString acceptLabel() const;
    QString rejectLabel() const;
    bool isProgressIndicatorVisible() const;
    bool isAcceptEnabled() const;
    bool isRejected() const;
    bool isAccepted() const;
    QGraphicsWidget *content() const;
    QString title() const;

private:
    Q_DECLARE_PRIVATE(SimpleSheet)
    Q_DISABLE_COPY(SimpleSheet)
    SimpleSheetPrivate *d_ptr;    // 0x1c
};

}

#endif
