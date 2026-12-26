#ifndef UIHELPERS_H
#define UIHELPERS_H

class MContainer;
class MHelpButton;
class MLabel;
class MSeparator;
class QGraphicsLinearLayout;
class QGraphicsWidget;
class QString;

// The parent is not used by any of them.
MSeparator *createSeparator(QGraphicsWidget *parent, const QString &styleName);
MLabel *createHeader(QGraphicsWidget *parent, QGraphicsLinearLayout *layout, const QString &containerStyle,
                     const QString &labelStyle, MHelpButton *helpButton);
MContainer *createContainer(QGraphicsWidget *parent, const QString &styleName, bool headerVisible);

#endif
