#include "devmodewidget.h"
#include "devmode.h"
#include "devmodemain.h"
#include "devmodestatus.h"
#include "lineread.h"
#include "run.h"
#include <MButton>
#include <MDialog>
#include <MImageWidget>
#include <MMessageBox>
#include <MProgressIndicator>
#include <MSeparator>
#include <QDBusConnection>
#include <QGraphicsGridLayout>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <unistd.h>

LineRead G_lr;

static char *xstrdup(const char *s);
static MLabel *createInstalledLabel();
char *read_first_line(int fd);
bool getConfirmDialogState(QObject *sender);
void showConfirmDialog(QObject *receiver, const char *slot, QString title, QString text);
int splitLine(char *line, char **package, char **installed, char **dependencies, char **titleId);

DevModeWidget::DevModeWidget(DevModeMain *main, QGraphicsWidget *parent) :
    MWidgetController(parent),
    main(main),
    masterSwitch(0),
    separator(0),
    taintedIcon(0)
{
    setStyleName("CommonPanelInverted");

    QDBusConnection::sessionBus().registerService("com.nokia.devmodeapplet");
    QDBusConnection::sessionBus().connect("", "", "com.nokia.devmodeapplet", "devmode_signal",
                                          this, SLOT(dbusDevmodeSignal(QString, QString)));
    QDBusConnection::systemBus().connect("", "", "com.nokia.package_manager", "operation_progress",
                                         this, SLOT(dbusOperationProgress(QString, QString, QString, int)));
    QDBusConnection::systemBus().connect("", "", "com.nokia.package_manager", "operation_complete",
                                         this, SLOT(dbusOperationComplete(QString, QString, QString, QString, bool)));

    initWidget();
    retranslateUi();
}

void DevModeWidget::retranslateUi()
{
    masterLabel->setText(qtTrId("qtn_devmode_devmodeswitch"));
    retranslateSwitches();
}

// Reads up to the next complete line of the package list
static inline bool nextPackage(char **line, char **package, char **installed, char **dependencies, char **titleId)
{
    int length;
    while ((length = lineread(&G_lr, line)) >= 0) {
        if (length == 0) {
            continue;
        }
        if (splitLine(*line, package, installed, dependencies, titleId)) {
            return true;
        }
    }
    return false;
}

void MousePressLabel::itemButtonNotificationClosed()
{
    if (getConfirmDialogState(sender())) {
        widget->runDetached(this, SLOT(installAborted()), "install", package, 0);
    } else {
        MButton *button = dynamic_cast<MButton *>(item);
        if (button) {
            button->blockSignals(true);
            button->setChecked(false);
            button->blockSignals(false);
        }
    }
}

void DevModeWidget::retranslateSwitches()
{
    if (!separator) {
        return;
    }

    for (int i = layout->count() - 1; i >= 0; i--) {
        QGraphicsLayoutItem *item = layout->itemAt(i);
        if (item == separator) {
            break;
        }
        MousePressLabel *label = dynamic_cast<MousePressLabel *>(item);
        if (label) {
            label->setText(qtTrId(label->titleId));
        }
    }
}

void DevModeWidget::checkTainted()
{
    struct stat st;
    if (stat("/var/lib/developer-mode/activation.log", &st) >= 0) {
        addTainted();
    }
}

void DevModeWidget::dbusDevmodeSignal(QString type, QString text)
{
    if (type == "message") {
        insertText("msg: ", text);
        return;
    }

    if (type == "abort") {
        insertText("operation aborted!: ", text);
        emit operationAborted();
    } else if (type == "master") {
        insertText("master: ", text);
        if (text == "enabled") {
            addSwitches();
            masterSwitch->blockSignals(true);
            masterSwitch->setChecked(true);
            masterSwitch->blockSignals(false);
        } else {
            removeSwitches();
            masterSwitch->blockSignals(true);
            masterSwitch->setChecked(false);
            masterSwitch->blockSignals(false);
        }
    } else if (type == "installed") {
        insertText("installed: ", text);
#ifndef NON_MATCHING
        dynamic_cast<MousePressLabel *>(operation)->installComplete();
#else
        if (MousePressLabel *label = dynamic_cast<MousePressLabel *>(operation))
            label->installComplete();
#endif
    }

    disconnect(SIGNAL(operationAborted()));
    masterSwitch->setEnabled(true);
    activateSwitches(true);
    progress->setValue(-5);
}

DevModeWidget::~DevModeWidget()
{
}

void DevModeWidget::insertText(const char *, QString)
{
}

void DevModeWidget::devmodeSwitchToggled(bool on)
{
    if (on) {
        int fd = runFg(DevMode::command, "needreboot", 0);
        const char *answer = read_first_line(fd);
        ::close(fd);
        wait(0);

        QString text = qtTrId("qtn_devmode_enabledialog_text");
        if (*answer == '1' || *answer == 'y') {
            text.append("\n\n").append(qtTrId("qtn_devmode_reboot_required"));
        }
        showConfirmDialog(this, SLOT(masterSwitchNotificationClosed()), qtTrId("qtn_devmode_enabledialog_title"), text);
    } else {
        runDetached(this, SLOT(disableAborted()), "disable", 0);
    }
}

bool getConfirmDialogState(QObject *sender)
{
    if (!sender) {
        return false;
    }
    MDialog *dialog = qobject_cast<MDialog *>(sender);
    if (!dialog) {
        return false;
    }
    MButtonModel *button = dialog->clickedButton();
    if (!button) {
        return false;
    }
    return button->role() == M::AcceptRole;
}

MousePressLabel::MousePressLabel(const char *package, const char *dependencies, const char *titleId,
                                 bool installed, int row, DevModeWidget *widget)
{
    this->package = xstrdup(package);
    this->dependencies = xstrdup(dependencies);
    this->titleId = xstrdup(titleId);
    this->installed = installed;
    this->row = row;
    this->widget = widget;

    if (installed) {
        item = createInstalledLabel();
    } else {
        MButton *button = new MButton(qtTrId("qtn_devmode_installbutton"));
        button->setStyleName("CommonListButtonInverted");
        button->setViewType(MButton::toggleType);
        button->setCheckable(true);
        button->setChecked(false);
        connect(button, SIGNAL(toggled(bool)), this, SLOT(itemButtonPressed(bool)));
        item = button;
    }

    setStyleName("CommonSingleTitleInverted");
    setMinimumSize(QSizeF(200, 10));
}

MousePressLabel::~MousePressLabel()
{
    free(titleId);
    free(dependencies);
    free(package);
}

bool DevModeWidget::checkNotInProgress()
{
    char target[20];
    if (readlink(DevMode::pidfile, target, sizeof(target)) <= 0) {
        return true;
    }

    int fd = runFg(DevMode::command, "chkpid", 0);
    const char *answer = read_first_line(fd);
    ::close(fd);
    wait(0);
    return *answer == '0';
}

void showConfirmDialog(QObject *receiver, const char *slot, QString title, QString text)
{
    MMessageBox *dialog = new MMessageBox(title, text, M::NoStandardButton);
    dialog->addButton(qtTrId("qtn_comm_ok"), M::AcceptRole);
    if (slot) {
        dialog->addButton(qtTrId("qtn_comm_cancel"));
        QObject::connect(dialog, SIGNAL(finished(int)), receiver, slot);
    }
    dialog->appear(MSceneWindow::DestroyWhenDone);
}

void MousePressLabel::installComplete()
{
    QGraphicsGridLayout *layout = widget->layout;
    for (int i = layout->count() - 1; i >= 0; i--) {
        QGraphicsLayoutItem *layoutItem = layout->itemAt(i);
        if (layoutItem == item) {
            layout->removeAt(i);
            layoutItem->setParentLayoutItem(0);
            delete item;
            item = createInstalledLabel();
            layout->addItem(item, row, 2, Qt::AlignRight);
            installed = true;
            break;
        }
    }
}

void DevModeWidget::dbusOperationComplete(QString, QString, QString, QString, bool)
{
}

char *read_first_line(int fd)
{
    char *line;
    int length;

    lineread_init(&G_lr, fd);
    while ((length = lineread(&G_lr, &line)) >= 0) {
        if (length == 0) {
            continue;
        }
        break;
    }

    char rest[512];
    while (read(fd, rest, sizeof(rest)) > 0) {
    }

    if (length <= 0) {
        line = G_lr.buf;
        *line = 0;
    }
    return line;
}

void DevModeWidget::addSwitches()
{
    if (separator) {
        return;
    }

    if (taintedIcon) {
        for (int i = layout->count() - 1; i >= 0; i--) {
            QGraphicsLayoutItem *item = layout->itemAt(i);
            if (item == taintedIcon) {
                item->setParentLayoutItem(0);
                layout->removeAt(i);
                delete item;
                taintedIcon = 0;
                break;
            }
        }
        if (taintedIcon) {
            delete taintedIcon;
            taintedIcon = 0;
        }
    }

    char *line;
    char *package;
    char *installed;
    char *dependencies;
    char *titleId;

    lineread_init(&G_lr, runFg(DevMode::command, "toolpkgs", 0));
    if (!nextPackage(&line, &package, &installed, &dependencies, &titleId)) {
#ifdef NON_MATCHING
        ::close(G_lr.fd);
#endif
        wait(0);
        return;
    }

    separator = new MSeparator;
    separator->setStyleName("CommonItemDividerInverted");
    layout->addItem(separator, 2, 0, 1, 3);

    int row = 3;
    bool more = true;
    while (more) {
        bool isInstalled = *installed == '1';
        MousePressLabel *label = new MousePressLabel(package, dependencies, titleId, isInstalled, row, this);
        layout->addItem(label, row, 0);
        layout->addItem(label->item, row, 2, Qt::AlignRight);
        row++;
        more = nextPackage(&line, &package, &installed, &dependencies, &titleId);
    }

    retranslateSwitches();
    haxMinimumHeight();
#ifdef NON_MATCHING
    ::close(G_lr.fd);
#endif
    wait(0);
}

void DevModeWidget::initWidget()
{
    bool idle = checkNotInProgress();

    masterLabel = new MLabel;
    masterLabel->setStyleName("CommonSingleTitleInverted");
    masterLabel->setSizePolicy(QSizePolicy::MinimumExpanding, QSizePolicy::Fixed);

    bool enabled = DevModeStatus::instance().getStatus();

    masterSwitch = new MButton;
    masterSwitch->setViewType(MButton::switchType);
    masterSwitch->setCheckable(true);
    masterSwitch->setChecked(enabled);
    masterSwitch->setEnabled(idle);
    masterSwitch->setStyleName("CommonRightSwitchInverted");
    connect(masterSwitch, SIGNAL(toggled(bool)), this, SLOT(devmodeSwitchToggled(bool)));

    layout = new QGraphicsGridLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setVerticalSpacing(16);
    layout->addItem(masterLabel, 0, 0, Qt::AlignLeft | Qt::AlignVCenter);
    layout->addItem(masterSwitch, 0, 2, Qt::AlignRight | Qt::AlignVCenter);

    progress = new MProgressIndicator(0, MProgressIndicator::barType);
    progress->setStyleName("CommonProgressBarInverted");
    progress->setRange(-5, 100);
    progress->setValue(idle ? -5 : 0);

    if (enabled) {
        addSwitches();
        activateSwitches(idle);
    } else {
        checkTainted();
    }
}

int splitLine(char *line, char **package, char **installed, char **dependencies, char **titleId)
{
    char *p = line;

    while (*p == ' ') p++;
    *package = p;
    while (*p != ' ' && *p) p++;
    if (!*p) return 0;
    *p++ = 0;

    while (*p == ' ') p++;
    *installed = p;
    while (*p != ' ' && *p) p++;
    if (!*p) return 0;
    *p++ = 0;

    while (*p == ' ') p++;
    if (!*p) return 0;
    *dependencies = p;
    while (*p != ' ' && *p) p++;
    if (!*p) return 0;
    *p++ = 0;

    while (*p == ' ') p++;
    if (!*p) return 0;
    *titleId = p;
    while (*p != '\n' && *p) p++;
    if (*p == '\n') *p = 0;
    return 1;
}

void MousePressLabel::installAborted()
{
    MButton *button = dynamic_cast<MButton *>(item);
    if (button) {
        button->blockSignals(true);
        button->setChecked(false);
        button->blockSignals(false);
    }
}

void DevModeWidget::masterSwitchNotificationClosed()
{
    if (getConfirmDialogState(sender())) {
        runDetached(this, SLOT(enableAborted()), "enable", 0);
    } else {
        enableAborted();
    }
}

void MousePressLabel::itemButtonPressed(bool)
{
    QString packages = QString("<br/><center>").append(QString(dependencies).replace(",", "<br/>")).append("</center>");
    QString text = qtTrId("qtn_devmode_installdialog_text").append("<br/><center>").append(package).append("</center><br/>")
                   .append(qtTrId("qtn_devmode_packages_coinstalled").arg(packages));
    showConfirmDialog(this, SLOT(itemButtonNotificationClosed()), qtTrId("qtn_devmode_installdialog_title"), text);
}

void DevModeWidget::dbusOperationProgress(QString, QString, QString, int percentage)
{
    progress->setValue(percentage);
    insertText("progress: ", QString::number(percentage));
}

void DevModeWidget::disableAborted()
{
    masterSwitch->blockSignals(true);
    masterSwitch->setChecked(true);
    masterSwitch->blockSignals(false);
}

void MousePressLabel::mousePressEvent(QGraphicsSceneMouseEvent *)
{
    if (!installed) {
        return;
    }

    QString name = QString("<br/><center>").append(package).append("</center><br/>");
    QString packages = QString("<br/><center>").append(QString(dependencies).replace(",", "<br/>")).append("</center>");
    QString text = qtTrId("qtn_devmode_metapackage_info").arg(name).arg(packages);
    showConfirmDialog(0, 0, "", text);
}

void DevModeWidget::removeSwitches()
{
    if (!separator) {
        return;
    }

    for (int i = layout->count() - 1; i >= 0; i--) {
        QGraphicsLayoutItem *item = layout->itemAt(i);
        layout->removeAt(i);
        if (item) {
            item->setParentLayoutItem(0);
            delete item;
        }
        if (item == separator) {
            separator = 0;
            break;
        }
    }
    addTainted();
    haxMinimumHeight();
}

static char *xstrdup(const char *s)
{
    char *copy = strdup(s);
    if (!copy) {
        exit(1);
    }
    return copy;
}

void DevModeWidget::runDetached(QObject *receiver, const char *abortSlot, ...)
{
    masterSwitch->setEnabled(false);
    activateSwitches(false);
    disconnect(SIGNAL(operationAborted()));
    connect(this, SIGNAL(operationAborted()), receiver, abortSlot);
    operation = receiver;
    progress->setValue(0);

    va_list ap;
    va_start(ap, abortSlot);
    vrunBg(DevMode::command, ap);
    va_end(ap);
}

void DevModeWidget::enableAborted()
{
    masterSwitch->blockSignals(true);
    masterSwitch->setChecked(false);
    masterSwitch->blockSignals(false);
}

void DevModeWidget::haxMinimumHeight()
{
    layout->updateGeometry();
    QSizeF own = sizeHint(Qt::PreferredSize);
    QSizeF needed = layout->sizeHint(Qt::PreferredSize);
    setMinimumHeight(own.height() + needed.height());
}

void DevModeWidget::addTainted()
{
    taintedIcon = new MImageWidget;
    taintedIcon->setImage("icon-m-transfer-error", QSize(30, 30));
    taintedIcon->setPreferredWidth(52);
    taintedIcon->setSizePolicy(QSizePolicy::Minimum, QSizePolicy::Fixed);
    layout->addItem(taintedIcon, 0, 1, Qt::AlignRight | Qt::AlignVCenter);
}

void DevModeWidget::activateSwitches(bool on)
{
    main->setProgressIndicatorVisible(!on);
    if (!separator) {
        return;
    }

    for (int i = layout->count() - 1; i >= 0; i--) {
        QGraphicsLayoutItem *item = layout->itemAt(i);
        if (item == separator) {
            break;
        }
        MButton *button = dynamic_cast<MButton *>(item);
        if (button) {
            button->setEnabled(on);
        }
    }
}

static MLabel *createInstalledLabel()
{
    static const QColor color("#444");
    MLabel *label = new MLabel(qtTrId("qtn_devmode_installedpackage").append("  "));
    label->setColor(color);
    label->setAlignment(Qt::AlignRight);
    label->setWindowFrameMargins(20, 20, 20, 20);
    return label;
}
