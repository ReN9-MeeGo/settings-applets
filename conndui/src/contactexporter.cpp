#include "contactexporter.h"
#include <QContact>
#include <QContactAvatar>
#include <QContactFetchHint>
#include <QContactManager>
#include <QContactName>
#include <QDebug>
#include <QFile>
#include <QFileInfo>
#include <QImage>
#include <QTemporaryFile>
#include <QTextStream>
#include <QUrl>
#include <QVersitContactExporter>
#include <QVersitContactImporter>
#include <QVersitReader>
#include <QVersitWriter>

QTM_USE_NAMESPACE

namespace ConnUi {

const QString ContactExporter::ContactIriPrefix = "contact:";

QTemporaryFile *ContactExporter::createContactCardFile(const QString &contactIri)
{
    QContact contact;
    if (!contactFromIri(contactIri, contact)) {
        return 0;
    }

    QList<QContact> contacts;
    contacts.append(contact);
    QVersitContactExporter exporter;
    if (!exporter.exportContacts(contacts, QVersitDocument::VCard30Type)) {
        qWarning() << "Versit Exporter was unable to export contact" << contactIri << ".";
        return 0;
    }
    QList<QVersitDocument> documents = exporter.documents();
    if (documents.isEmpty()) {
        qWarning() << "No versit document to export" << contactIri << ".";
        return 0;
    }

    QContactDetail detail = contact.detail(QContactName::DefinitionName);
    QContactName name = contact.detail<QContactName>();
    QString fileName = QString("%1_XXXXXX.vcf").arg(name.lastName());
    QTemporaryFile *file = new QTemporaryFile(fileName);
    if (!file->open()) {
        qWarning() << "Could not open contact file" << QFileInfo(*file).absoluteFilePath() << ".";
        return 0;
    }
    QVersitWriter writer;
    writer.setDevice(file);
    writer.startWriting(documents);
    writer.waitForFinished();
    file->close();
    return file;
}

bool ContactExporter::resolveContactAvatar(const QString &contactIri, QImage &image)
{
    QContact contact;
    if (!contactFromIri(contactIri, contact)) {
        return false;
    }
    QContactAvatar avatar = contact.detail<QContactAvatar>();
    QUrl url = avatar.imageUrl();
    image = QImage(url.toLocalFile());
    return true;
}

bool ContactExporter::contactFromIri(const QString &contactIri, QContact &contact)
{
    if (!contactIri.startsWith(ContactIriPrefix)) {
        qWarning() << "Not a contact IRI: " << contactIri << ". ";
        return false;
    }

    QContactFetchHint hint;
    if (!QContactManager::availableManagers().contains("tracker")) {
        qWarning() << "Cannot find tracker contact manager. ";
        return false;
    }

    QContactManager manager("tracker");
    bool ok;
    QContactLocalId id = contactIri.mid(ContactIriPrefix.length()).toUInt(&ok);
    if (!ok) {
        qWarning() << "Contact IRI \"" << contactIri << "\" not valid.";
        return false;
    }
    contact = manager.contact(id, hint);
    if (contact.isEmpty()) {
        qWarning() << "Cannot fetch contact. ";
        return false;
    }
    return true;
}

bool ContactExporter::isContactType(const QFileInfo &filePath)
{
    QString suffix = filePath.completeSuffix();
    if (suffix == "vcf" || suffix == "vcard") {
        return true;
    }
    if (suffix.isEmpty()) {
        QFile file(filePath.absoluteFilePath());
        if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
            qWarning("NfcFileSendDialog: Unable to open file for reading");
            return false;
        }
        QTextStream stream(&file);
        QString line = stream.readLine();
        file.close();
        if (line.contains("BEGIN:VCARD")) {
            return true;
        }
    }
    return false;
}

bool ContactExporter::resolveContactInfo(const QFileInfo &filePath, QString &firstName, QString &lastName)
{
    QFile file(filePath.absoluteFilePath());
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qWarning("NfcFileSendDialog: Unable to open file for reading");
        return false;
    }
    QVersitReader reader;
    reader.setDevice(&file);
    if (!reader.startReading()) {
        qWarning("Unable to start reading vcard");
        return false;
    }
    reader.waitForFinished();
    file.close();
    QVersitContactImporter importer;
    if (!importer.importDocuments(reader.results())) {
        qWarning("Unable to import vcards to contacts");
        return false;
    }
    QList<QContact> contacts = importer.contacts();
    if (contacts.isEmpty()) {
        qWarning("QVersitContactImporter imported no contacts");
        return false;
    }
    QContactName name = contacts.first().detail<QContactName>();
    firstName = name.firstName();
    lastName = name.lastName();
    return !firstName.isEmpty() || !lastName.isEmpty();
}

}
