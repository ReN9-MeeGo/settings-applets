// objdiff-rename: T.* T.clone0
#include "mimetyperesolver.h"
#include <QFile>
#include <QFileInfo>
#include <QHash>
#include <QRegExp>
#include <QStringList>

namespace ConnUi {

// Types that were found once, by their file name pattern.
static QHash<QString, QString> mimeTypes;

QString MimeTypeResolver::mimeTypeForFilePath(const QString &filePath)
{
    QFileInfo fileInfo(filePath);
    QString fileName = fileInfo.fileName();
    foreach (const QString &pattern, mimeTypes.keys()) {
        QRegExp regExp(pattern, Qt::CaseInsensitive);
        regExp.setPatternSyntax(QRegExp::Wildcard);
        if (regExp.exactMatch(fileName)) {
            return mimeTypes[pattern];
        }
    }

    QFile globs("/usr/share/mime/globs2");
    if (!globs.exists() || !globs.open(QIODevice::ReadOnly)) {
        return QString();
    }
    for (QByteArray line = globs.readLine(); !line.isEmpty(); line = globs.readLine()) {
        line.chop(1);
        QList<QByteArray> fields = line.split(':');
        QRegExp regExp(fields.last(), Qt::CaseInsensitive);
        regExp.setPatternSyntax(QRegExp::Wildcard);
        if (regExp.exactMatch(fileName)) {
            globs.close();
            mimeTypes.insert(regExp.pattern(), fields[1]);
            return fields[1];
        }
    }
    globs.close();
    return QLatin1String("application/octet-stream");
}


QString MimeTypeResolver::iconForFileAndMimeType(const QString &fileName, const QString &mimeType)
{
    QStringList parts = mimeType.toLower().split("/");
    QString type = parts.at(0);
    QString subType;
    if (parts.count() > 1) {
        subType = parts.at(1);
    }

    if (type == "application") {
        if (subType == "pdf" || subType == "x-pdf") {
            return "icon-m-content-pdf-inverse";
        } else if (subType == "msword") {
            return "icon-m-content-word-inverse";
        } else if (subType == "vnd.ms-excel") {
            return "icon-m-content-excel-inverse";
        } else if (subType == "vnd.ms-powerpoint") {
            return "icon-m-content-powerpoint-inverse";
        } else if (subType == "vcard") {
            return "icon-m-content-avatar-placeholder-inverse";
        }
    } else if (type == "image") {
        return "icon-m-content-image-inverse";
    } else if (type == "video") {
        return "icon-m-content-videos-inverse";
    } else if (type == "audio") {
        return "icon-m-content-audio-inverse";
    } else if (type == "text") {
        if (subType == "x-vcard") {
            return "icon-m-content-avatar-placeholder-inverse";
        }
    }

    QStringList nameParts = fileName.split(".");
    if (nameParts.count() > 1) {
        QString extension = nameParts.at(nameParts.count() - 1).toLower();
        if (extension == "vcf" || extension == "vcard") {
            return "icon-m-content-avatar-placeholder-inverse";
        } else if (extension == "png" || extension == "jpg" || extension == "jpeg" || extension == "gif") {
            return "icon-m-content-image-inverse";
        }
    }
    return "icon-m-content-file-unknown-inverse";
}

}
