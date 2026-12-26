#ifndef FORWARDINGSHEET_H
#define FORWARDINGSHEET_H

#include <MSheet>
#include <QString>
#include "cellularaction.h"

class MTextEdit;

// asks for the number of a divert
class ForwardingSheet : public MSheet    // sizeof 0x2c
{
    Q_OBJECT

public:
    ForwardingSheet(const QString &number, CellularAction::DivertType type);
    virtual ~ForwardingSheet();

    QString number();
    CellularAction::DivertType divertType();

signals:
    void accepted();
    void rejected();
    void launchContentPicker();

private slots:
    void numberChanged();
    void focusEdit();

private:
    void setLayout();

    MTextEdit *m_edit;                    // 0x1c
    QString m_number;                     // 0x20
    CellularAction::DivertType m_type;    // 0x24
    int m_attributes;                     // 0x28, input method attribute extension
};

#endif
