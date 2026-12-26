#ifndef SIMPLESHEET_H
#define SIMPLESHEET_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include "connduicommon_export.h"
#include <MSheet>
#include <QString>

class MWindow;
class QGraphicsWidget;

namespace ConnUi {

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
    void setAcceptLabel(const QString &);
    void setRejectLabel(const QString &);
    void setProgressIndicatorVisible(bool);
    void setTitle(const QString &);
    void setContent(QGraphicsWidget *);
    QString acceptLabel() const;
    QString rejectLabel() const;
    bool isProgressIndicatorVisible() const;
    bool isAcceptEnabled() const;
    bool isRejected() const;
    bool isAccepted() const;
    QGraphicsWidget *content() const;
    QString title() const;

private:
    // members: see notes
};

}

#endif
