#ifndef CONTACTPICKER_H
#define CONTACTPICKER_H

// Parts of libcontactswidgets that are missing in telephony-headers. Names of the parameters and of
// the enumerators are guesses, the types come from the exported symbols.

#include <MDialog>
#include <QContact>
#include <QContactDetail>
#include <QContactId>
#include <QList>
#include <contactswidgets/contactspickerfilter.h>

class ContactsGui
{
public:
    static void openContactPicker(QObject *receiver, const char *doneSlot, bool singleSelection,
                                  ContactsPickerFilter::FilterFlags filter,
                                  ContactsPickerSort::SortOrder sortOrder = ContactsPickerSort::DefaultSortOrder,
                                  QList<QtMobility::QContactId> selected = QList<QtMobility::QContactId>());
};

class ContactDetailSelector : public MDialog    // sizeof 0x20
{
public:
    enum SelectionMode { SingleSelection = 0 };

    ContactDetailSelector(const QtMobility::QContact &contact, const QList<QtMobility::QContactDetail> &details,
                          SelectionMode mode);
    virtual ~ContactDetailSelector();

private:
    void *d_ptr;
};

#endif
