#ifndef AMPMBUTTONSTYLE_H
#define AMPMBUTTONSTYLE_H


#include <mbuttonstyle.h>

class AMPMButtonStyle : public MButtonStyle
{
    Q_OBJECT
    M_STYLE(AMPMButtonStyle)

};

class Q_DECL_EXPORT AMPMButtonStyleContainer : public MButtonStyleContainer
{
    M_STYLE_CONTAINER(AMPMButtonStyle)
};

#endif
