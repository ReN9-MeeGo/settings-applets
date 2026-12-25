#ifndef NETWORKMODEHANDLER_H
#define NETWORKMODEHANDLER_H

// DRAFT made by tools/genheaders.py. "?" marks a return type that is not known yet.

#include <CellularQt/RadioAccess>
#include <QObject>

using namespace Cellular;

class NetworkModeHandler : public QObject    // sizeof 0x20
{
    Q_OBJECT

public:
    explicit NetworkModeHandler(QObject *);
    virtual ~NetworkModeHandler();
    virtual void retranslateUi();    // ?

signals:
    void networkModeChanged();
    void closeCombo();

public slots:
    void dismissModeWidget();
    void refresh();

private slots:
    void modeValueChanged(int value);
    void modeIndexChanged(int value);
    void disableChanges(bool disable);

public:
    void refresh(Cellular::RadioAccess::Mode);    // ?
    void forcedMode();    // ?
    void forcedMode(Cellular::RadioAccess::Mode);    // ?

private:
    // members: see notes
};

#endif
