#ifndef NFCAPPLICATIONSELECTIONDIALOG_H
#define NFCAPPLICATIONSELECTIONDIALOG_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <MAbstractCellCreator>
#include <MDialog>
#include <MListItem>
#include <QModelIndex>
#include <QString>
#include <QStringList>

class MWidget;

namespace ConnUi {

class NfcApplicationSelectionDialogPrivate    // sizeof 0x10
{

public:
    explicit NfcApplicationSelectionDialogPrivate(const QStringList &);

private:
    // members: see notes
};

class ApplicationItemCreator : public MAbstractCellCreator<MListItem>
{

public:
    virtual ~ApplicationItemCreator();
    virtual void updateCell(const QModelIndex &, MWidget *) const;    // ?

private:
    // members: see notes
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
    // members: see notes
};

}

#endif
