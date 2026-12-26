#ifndef CERTIFICATEFILELISTDIALOG_H
#define CERTIFICATEFILELISTDIALOG_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <DcpStylableWidget>
#include <QModelIndex>

class MLayout;
class QGraphicsWidget;

class CertificateFileListDialog : public DcpStylableWidget    // sizeof 0x44
{
    Q_OBJECT

public:
    explicit CertificateFileListDialog(QGraphicsWidget *);
    virtual ~CertificateFileListDialog();
    virtual bool back();

signals:
    void fileSelected(const QModelIndex &idx);

public slots:
    void fileItemClicked(const QModelIndex &idx);
    void modelPopulated();

public:
    void initWidget();    // ?
    void spinnerPolicy(MLayout *);    // ?
    void spinnerWidget();    // ?
    void listPolicy(MLayout *);    // ?
    void emptyPolicy(MLayout *);    // ?
    void titleLabelWidget(bool);    // ?
    void separatorWidget();    // ?
    void emptyWidget();    // ?
    void listWidget();    // ?

private:
    // members: see notes
};

#endif
