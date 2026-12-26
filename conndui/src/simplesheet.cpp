#include "simplesheet.h"
#include "simplesheet_p.h"
#include "simpleinputhandler.h"
#include <MBasicSheetHeader>
#include <MLabel>
#include <MPannableViewport>
#include <MPositionIndicator>
#include <QAction>
#include <QEventLoop>
#include <QGraphicsLinearLayout>
#include <QPointer>

namespace ConnUi {

SimpleSheetPrivate::SimpleSheetPrivate(SimpleSheet *qq)
    : QObject(qq),
      q_ptr(qq),
      header(0),
      titleLabel(0),
      layout(0),
      content(0),
      acceptEnabled(true),
      accepted(false),
      rejected(false)
{
    Q_Q(SimpleSheet);
    new SimpleInputHandler(q);
    connect(q, SIGNAL(sceneWindowStateChanged(MSceneWindow::SceneWindowState, MSceneWindow::SceneWindowState)),
            this, SLOT(setStyleNames()));
    connect(q, SIGNAL(disappeared()), this, SLOT(disappeared()));
}

SimpleSheetPrivate::~SimpleSheetPrivate()
{
    disappeared();
}

void SimpleSheetPrivate::createHeader()
{
    Q_Q(SimpleSheet);
    header = new MBasicSheetHeader(q);
    setStyleNames();
    q->setHeaderWidget(header);
}

void SimpleSheetPrivate::createTitleLabel()
{
    delete titleLabel;
    titleLabel = new MLabel;
    titleLabel->setTextElide(true);
    titleLabel->setText(title);
    setStyleNames();
    if (layout) {
        layout->insertItem(0, titleLabel);
    }
}

void SimpleSheetPrivate::createCentralWidget()
{
    Q_Q(SimpleSheet);
    MWidget *widget = new MWidget;
    layout = new QGraphicsLinearLayout(Qt::Vertical);
    layout->setSpacing(0);
    layout->setContentsMargins(0, 0, 0, 0);
    widget->setLayout(layout);
    if (titleLabel) {
        layout->addItem(titleLabel);
    }
    if (content) {
        layout->addItem(content);
    }
    layout->addStretch();
    MPannableViewport *viewport = new MPannableViewport;
    viewport->setWidget(widget);
    q->setCentralWidget(viewport);
}

void SimpleSheetPrivate::setStyleNames()
{
    Q_Q(SimpleSheet);
    if (q->styleName().endsWith("Inverted")) {
        if (titleLabel) {
            titleLabel->setStyleName("CommonHeaderInverted");
        }
        if (header) {
            header->setStyleName("Inverted");
        }
        MPannableViewport *viewport = qobject_cast<MPannableViewport *>(q->centralWidget());
        if (viewport && viewport->positionIndicator()) {
            viewport->positionIndicator()->setStyleName("CommonPositionIndicatorInverted");
        }
    } else {
        if (titleLabel) {
            titleLabel->setStyleName("CommonHeader");
        }
    }
}

void SimpleSheetPrivate::disappeared()
{
    Q_Q(SimpleSheet);
    if (!accepted && !rejected) {
        q->reject();
    }
}

SimpleSheet::SimpleSheet()
    : MSheet(),
      d_ptr(new SimpleSheetPrivate(this))
{
    setStatusBarVisibleInSystemwide(true);
}

SimpleSheet::~SimpleSheet()
{
    delete d_ptr;
}

void SimpleSheet::setAcceptLabel(const QString &label)
{
    Q_D(SimpleSheet);
    if (!d->header) {
        d->createHeader();
    }
    QAction *action = d->header->positiveAction();
    if (!action) {
        action = new QAction(d->header);
        action->setEnabled(d->acceptEnabled);
        connect(action, SIGNAL(triggered()), this, SLOT(accept()), Qt::QueuedConnection);
        d->header->setPositiveAction(action);
    }
    action->setText(label);
}

QString SimpleSheet::acceptLabel() const
{
    Q_D(const SimpleSheet);
    return d->header && d->header->positiveAction() ? d->header->positiveAction()->text() : QString();
}

void SimpleSheet::setRejectLabel(const QString &label)
{
    Q_D(SimpleSheet);
    if (!d->header) {
        d->createHeader();
    }
    QAction *action = d->header->negativeAction();
    if (!action) {
        action = new QAction(d->header);
        connect(action, SIGNAL(triggered()), this, SLOT(reject()), Qt::QueuedConnection);
        d->header->setNegativeAction(action);
    }
    action->setText(label);
}

QString SimpleSheet::rejectLabel() const
{
    Q_D(const SimpleSheet);
    return d->header && d->header->negativeAction() ? d->header->negativeAction()->text() : QString();
}

void SimpleSheet::setProgressIndicatorVisible(bool visible)
{
    Q_D(SimpleSheet);
    if (!d->header) {
        d->createHeader();
    }
    d->header->setProgressIndicatorVisible(visible);
}

bool SimpleSheet::isProgressIndicatorVisible() const
{
    Q_D(const SimpleSheet);
    if (d->header) {
        return d->header->isProgressIndicatorVisible();
    }
    return false;
}

void SimpleSheet::setAcceptEnabled(bool enabled)
{
    Q_D(SimpleSheet);
    d->acceptEnabled = enabled;
    if (d->header) {
        QAction *action = d->header->positiveAction();
        if (action) {
            // Twice in the original too.
            action->setEnabled(d->acceptEnabled);
            action->setEnabled(d->acceptEnabled);
        }
    }
}

bool SimpleSheet::isAcceptEnabled() const
{
    Q_D(const SimpleSheet);
    if (d->header) {
        QAction *action = d->header->positiveAction();
        if (action) {
            return action->isEnabled();
        }
    }
    return false;
}

void SimpleSheet::setTitle(const QString &title)
{
    Q_D(SimpleSheet);
    d->title = title;
    if (d->titleLabel) {
        d->titleLabel->setText(d->title);
    } else {
        d->createTitleLabel();
        d->createCentralWidget();
    }
}

QString SimpleSheet::title() const
{
    Q_D(const SimpleSheet);
    return d->title;
}

void SimpleSheet::setContent(QGraphicsWidget *content)
{
    Q_D(SimpleSheet);
    d->content = content;
    d->createCentralWidget();
}

QGraphicsWidget *SimpleSheet::content() const
{
    Q_D(const SimpleSheet);
    return d->content;
}

bool SimpleSheet::isAccepted() const
{
    Q_D(const SimpleSheet);
    return d->accepted;
}

bool SimpleSheet::isRejected() const
{
    Q_D(const SimpleSheet);
    return d->rejected;
}

void SimpleSheet::accept()
{
    done(true);
}

void SimpleSheet::reject()
{
    done(false);
}

void SimpleSheet::done(bool accepted)
{
    Q_D(SimpleSheet);
    d->accepted = accepted;
    d->rejected = !accepted;
    QPointer<SimpleSheet> guard(this);
    emit finished(accepted);
    if (guard) {
        if (accepted) {
            emit guard->accepted();
        } else {
            emit guard->rejected();
        }
    }
}

bool SimpleSheet::exec(MWindow *window)
{
    Q_D(SimpleSheet);
    QPointer<SimpleSheet> guard(this);
    QEventLoop loop;
    connect(this, SIGNAL(finished(bool)), &loop, SLOT(quit()));
    connect(this, SIGNAL(destroyed()), &loop, SLOT(quit()));
    if (window) {
        appear(window);
    } else {
        appearSystemwide(MSceneWindow::KeepWhenDone);
    }
    d->accepted = false;
    d->rejected = false;
    loop.exec();
    if (guard) {
        return d->accepted;
    }
    return false;
}

}
