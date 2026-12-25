#ifndef DATETIMEPANELVIEW_H
#define DATETIMEPANELVIEW_H

// DRAFT made by tools/genheaders.py. "?" marks a return type that is not known yet.

#include <MWidgetStyle>
#include <MWidgetView>
#include <QList>
#include "datetimepanelmodel.h"

class DateTimePanel;

class Q_DECL_EXPORT DateTimePanelView : public MWidgetView    // sizeof 0x10
{
    Q_OBJECT
    M_VIEW(DateTimePanelModel, MWidgetStyle)

public:
    explicit DateTimePanelView(DateTimePanel *);
    virtual ~DateTimePanelView();
    virtual void setupModel();

protected slots:
    virtual void updateData(const QList<const char*> &modifications);

private slots:
    void updateDateTime();

private:
    // members: see notes
};

#endif
