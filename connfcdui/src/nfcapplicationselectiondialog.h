#ifndef NFCAPPLICATIONSELECTIONDIALOG_H
#define NFCAPPLICATIONSELECTIONDIALOG_H

#include <MAbstractCellCreator>
#include <MDialog>
#include <MListItem>
#include <QModelIndex>
#include <QString>
#include <QStringList>

class MWidget;

namespace ConnUi {

class NfcApplicationSelectionDialogPrivate;

class ApplicationItemCreator : public MAbstractCellCreator<MListItem>
{

public:
    virtual void updateCell(const QModelIndex &, MWidget *) const;
};

class NfcApplicationSelectionDialog : public MDialog    // sizeof 0x20
{
    Q_OBJECT
    Q_PROPERTY(QString selectedApplication READ selectedApplication)

public:
    NfcApplicationSelectionDialog(const QStringList &, int);
    virtual ~NfcApplicationSelectionDialog();

public slots:
    virtual void done(int result);

public:
    QString selectedApplication() const;

private:
    NfcApplicationSelectionDialogPrivate *d_ptr;    // 0x1c
};

}

#endif
