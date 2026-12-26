#include "ampmbuttonview.h"

#include <MViewCreator>
#include "ampmbutton.h"

M_REGISTER_VIEW_NEW(AMPMButtonView, AMPMButton)

class AMPMButtonViewPrivate
{
public:
    AMPMButtonViewPrivate(AMPMButtonView *q);
    ~AMPMButtonViewPrivate();

    AMPMButton *controller;    // 0x0

private:
    Q_DECLARE_PUBLIC(AMPMButtonView)

    AMPMButtonView *q_ptr;     // 0x4
};

AMPMButtonView::AMPMButtonView(AMPMButton *controller) :
    MButtonView(controller),
    d_ptr(new AMPMButtonViewPrivate(this))
{
    d_ptr->controller = controller;
}

AMPMButtonView::~AMPMButtonView()
{
    delete d_ptr;
    d_ptr = 0;
}

AMPMButtonViewPrivate::AMPMButtonViewPrivate(AMPMButtonView *q) :
    controller(0),
    q_ptr(q)
{
}

AMPMButtonViewPrivate::~AMPMButtonViewPrivate()
{
}
