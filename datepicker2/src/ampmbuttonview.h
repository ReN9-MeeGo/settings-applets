#ifndef AMPMBUTTONVIEW_H
#define AMPMBUTTONVIEW_H

// DRAFT made by tools/genheaders.py. "?" marks a return type that is not known yet.

#include <MButtonView>
#include "ampmbuttonmodel.h"
#include "ampmbuttonstyle.h"

class AMPMButtonView : public MButtonView
{
    Q_OBJECT
    M_VIEW(AMPMButtonModel, AMPMButtonStyle)

public:
    virtual ~AMPMButtonView();

private:
    // members: see notes
};

#endif
