#ifndef AMPMBUTTONVIEW_H
#define AMPMBUTTONVIEW_H

#include <MButtonView>
#include "ampmbuttonmodel.h"
#include "ampmbuttonstyle.h"

class AMPMButton;
class AMPMButtonViewPrivate;

class AMPMButtonView : public MButtonView    // sizeof 0x10
{
    Q_OBJECT
    M_VIEW(AMPMButtonModel, AMPMButtonStyle)

public:
    explicit AMPMButtonView(AMPMButton *controller);
    virtual ~AMPMButtonView();

private:
    Q_DECLARE_PRIVATE(AMPMButtonView)

    AMPMButtonViewPrivate *d_ptr;    // 0xc
};

#endif
