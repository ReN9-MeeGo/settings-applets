#ifndef CERTIFICATESETTINGSWIDGET_H
#define CERTIFICATESETTINGSWIDGET_H

// Interface of libaegis_certman_ui.so.1, whose headers are not public: only what this applet uses.

#include <MWidget>
#include <QStringList>

class CertificateSettingsWidget : public MWidget
{
    Q_OBJECT

public:
    explicit CertificateSettingsWidget(MWidget *parent = 0);
    virtual ~CertificateSettingsWidget();
    void purposesDialog(const QStringList &purposes);
    void purposesAndPreferenceDialog(const QStringList &purposes, int preference);
    QStringList getPurposes();
    int getPreference();

private:
    void *m_unknown[11];
};

#endif
