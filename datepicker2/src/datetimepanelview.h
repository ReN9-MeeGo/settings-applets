#ifndef DATETIMEPANELVIEW_H
#define DATETIMEPANELVIEW_H

#include <MWidgetStyle>
#include <MWidgetView>
#include <QList>
#include "datetimepanelmodel.h"

class DateTimePanel;
class DateTimePanelViewPrivate;

class Q_DECL_EXPORT DateTimePanelView : public MWidgetView    // sizeof 0x10
{
    Q_OBJECT
    M_VIEW(DateTimePanelModel, MWidgetStyle)
    friend class DateTimePanelViewPrivate;

public:
    explicit DateTimePanelView(DateTimePanel *controller);
    virtual ~DateTimePanelView();
    virtual void setupModel();

protected slots:
    virtual void updateData(const QList<const char*> &modifications);

private slots:
    void updateDateTime();

private:
    Q_DECLARE_PRIVATE(DateTimePanelView)

    DateTimePanelViewPrivate *d_ptr;    // 0xc
};

#endif
