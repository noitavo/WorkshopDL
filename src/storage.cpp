#include "storage.h"
#include "games.h"
#ifdef Q_OS_WIN
#include <windows.h>
#include <wincred.h>
#endif

QString savedPassword(const QString &username) {
#ifdef Q_OS_WIN
    PCREDENTIALW credential = nullptr;
    if (CredReadW(L"WorkshopDL++/Steam", CRED_TYPE_GENERIC, 0, &credential)) {
        const QString user = QString::fromWCharArray(credential->UserName);
        const QString value = QString::fromUtf8(reinterpret_cast<const char *>(credential->CredentialBlob),
                                                int(credential->CredentialBlobSize));
        CredFree(credential);
        if (user == username)
            return value;
    }
#endif
    return {};
}
bool storePassword(const QString &username, const QString &password) {
#ifdef Q_OS_WIN
    const QByteArray bytes = password.toUtf8();
    if (bytes.size() > CRED_MAX_CREDENTIAL_BLOB_SIZE)
        return false;
    CREDENTIALW credential{};
    credential.Type = CRED_TYPE_GENERIC;
    credential.TargetName = const_cast<wchar_t *>(L"WorkshopDL++/Steam");
    const std::wstring user = username.toStdWString();
    credential.UserName = const_cast<wchar_t *>(user.c_str());
    credential.CredentialBlobSize = DWORD(bytes.size());
    credential.CredentialBlob = reinterpret_cast<LPBYTE>(const_cast<char *>(bytes.constData()));
    credential.Persist = CRED_PERSIST_LOCAL_MACHINE;
    return CredWriteW(&credential, 0) != FALSE;
#else
    return false;
#endif
}
void forgetPassword() {
#ifdef Q_OS_WIN
    CredDeleteW(L"WorkshopDL++/Steam", CRED_TYPE_GENERIC, 0);
#endif
}
QString savedApiKey() {
#ifdef Q_OS_WIN
    PCREDENTIALW credential = nullptr;
    if (CredReadW(L"WorkshopDL++/SteamWebApi", CRED_TYPE_GENERIC, 0, &credential)) {
        const QString value = QString::fromUtf8(reinterpret_cast<const char *>(credential->CredentialBlob),
                                                int(credential->CredentialBlobSize));
        CredFree(credential);
        return value;
    }
#endif
    return {};
}
bool storeApiKey(const QString &key) {
#ifdef Q_OS_WIN
    if (key.isEmpty()) {
        CredDeleteW(L"WorkshopDL++/SteamWebApi", CRED_TYPE_GENERIC, 0);
        return true;
    }
    const QByteArray bytes = key.toUtf8();
    if (bytes.size() > CRED_MAX_CREDENTIAL_BLOB_SIZE)
        return false;
    CREDENTIALW credential{};
    credential.Type = CRED_TYPE_GENERIC;
    credential.TargetName = const_cast<wchar_t *>(L"WorkshopDL++/SteamWebApi");
    credential.CredentialBlobSize = DWORD(bytes.size());
    credential.CredentialBlob = reinterpret_cast<LPBYTE>(const_cast<char *>(bytes.constData()));
    credential.Persist = CRED_PERSIST_LOCAL_MACHINE;
    return CredWriteW(&credential, 0) != FALSE;
#else
    return false;
#endif
}

QString dataRoot() {
    const QString path = QCoreApplication::applicationDirPath() + QStringLiteral("/data");
    QDir().mkpath(path);
    return path;
}
QString defaultDownloadRoot() {
    return QStandardPaths::writableLocation(QStandardPaths::DownloadLocation) +
           QStringLiteral("/WorkshopDL++");
}
QString workshopUrl(const QString &id) {
    return QStringLiteral("https://steamcommunity.com/sharedfiles/filedetails/?id=") + id;
}
bool validId(const QString &id) {
    static const QRegularExpression re(QStringLiteral("^[1-9][0-9]{0,19}$"));
    bool ok = false;
    id.toULongLong(&ok);
    return ok && re.match(id).hasMatch();
}
QString workshopFolderName(const QString &title, const QString &id) {
    static const QRegularExpression invalid(QStringLiteral(R"([\x00-\x1f<>:"/\\|?*])"));
    static const QRegularExpression device(
        QStringLiteral("^(CON|PRN|AUX|NUL|COM[1-9¹²³]|LPT[1-9¹²³]) *(?:\\.|$)"),
        QRegularExpression::CaseInsensitiveOption);
    QString name = title.simplified();
    if (name.isEmpty() || name == id)
        return id;
    name.replace(invalid, QStringLiteral("_"));
    name.truncate(qMin(name.size(), qsizetype(120)));
    if (name.back().isHighSurrogate())
        name.chop(1);
    while (!name.isEmpty() && (name.back() == QLatin1Char('.') || name.back().isSpace()))
        name.chop(1);
    if (name.isEmpty())
        return id;
    if (device.match(name).hasMatch())
        name.prepend(QLatin1Char('_'));
    return QStringLiteral("%1 [%2]").arg(name, id);
}
QString workshopFolderId(const QString &name) {
    if (validId(name))
        return name;
    const qsizetype offset = name.lastIndexOf(QStringLiteral(" ["));
    if (offset <= 0 || !name.endsWith(QLatin1Char(']')))
        return {};
    const QString id = name.mid(offset + 2, name.size() - offset - 3);
    return validId(id) ? id : QString();
}
QString itemStatusText(const QString &status) {
    static constexpr const char *names[]{
        QT_TRANSLATE_NOOP("ItemStatus", "Resolving"),
        QT_TRANSLATE_NOOP("ItemStatus", "Unresolved"),
        QT_TRANSLATE_NOOP("ItemStatus", "Ready"),
        QT_TRANSLATE_NOOP("ItemStatus", "Collection"),
        QT_TRANSLATE_NOOP("ItemStatus", "Downloading"),
        QT_TRANSLATE_NOOP("ItemStatus", "Verifying"),
        QT_TRANSLATE_NOOP("ItemStatus", "Completed"),
        QT_TRANSLATE_NOOP("ItemStatus", "Failed"),
        QT_TRANSLATE_NOOP("ItemStatus", "Cancelled"),
        QT_TRANSLATE_NOOP("ItemStatus", "Missing files"),
        QT_TRANSLATE_NOOP("ItemStatus", "Incomplete"),
        QT_TRANSLATE_NOOP("ItemStatus", "Unavailable"),
        QT_TRANSLATE_NOOP("ItemStatus", "Update available"),
        QT_TRANSLATE_NOOP("ItemStatus", "Downloaded"),
        QT_TRANSLATE_NOOP("ItemStatus", "Modified"),
        QT_TRANSLATE_NOOP("ItemStatus", "Enabled"),
        QT_TRANSLATE_NOOP("ItemStatus", "Disabled"),
        QT_TRANSLATE_NOOP("ItemStatus", "Not installed"),
        QT_TRANSLATE_NOOP("ItemStatus", "Unmanaged"),
    };
    for (const auto *name : names)
        if (status == QLatin1StringView(name))
            return QCoreApplication::translate("ItemStatus", name);
    return status;
}
QStringList parseIds(const QString &text) {
    QStringList result;
    QSet<QString> seen;
    const auto tokens = text.split(QRegularExpression(QStringLiteral("[\\s,;]+")), Qt::SkipEmptyParts);
    for (QString token : tokens) {
        QString id;
        if (validId(token))
            id = token;
        else {
            if (token.startsWith(QStringLiteral("steamcommunity.com/"), Qt::CaseInsensitive))
                token.prepend(QStringLiteral("https://"));
            const QUrl url(token);
            const auto host = url.host().toLower();
            const auto path = url.path().toLower();
            if ((url.scheme() == QStringLiteral("https") || url.scheme() == QStringLiteral("http")) &&
                (host == QStringLiteral("steamcommunity.com") ||
                 host == QStringLiteral("www.steamcommunity.com")) &&
                (path == QStringLiteral("/sharedfiles/filedetails/") ||
                 path == QStringLiteral("/workshop/filedetails/") ||
                 path == QStringLiteral("/sharedfiles/filedetails") ||
                 path == QStringLiteral("/workshop/filedetails"))) {
                const QString value = QUrlQuery(url).queryItemValue(QStringLiteral("id"));
                if (validId(value))
                    id = value;
            }
        }
        if (!id.isEmpty() && !seen.contains(id)) {
            seen.insert(id);
            result.append(id);
        }
    }
    return result;
}
QString sizeText(qint64 bytes) {
    if (bytes <= 0)
        return bytes == 0 ? QStringLiteral("0 B") : QString();
    double n = double(bytes);
    const QStringList units{QStringLiteral("B"), QStringLiteral("KB"), QStringLiteral("MB"),
                            QStringLiteral("GB"), QStringLiteral("TB")};
    int i = 0;
    while (n >= 1024 && i < 4) {
        n /= 1024;
        ++i;
    }
    return QString::number(n, 'f', i ? 1 : 0) + QLatin1Char(' ') + units[i];
}
QString gameName(const QString &id) {
    for (const auto &p : gameProfiles())
        if (p.id == id)
            return p.name;
    const QString known = knownGameName(id);
    if (!known.isEmpty())
        return known;
    return id.isEmpty() ? QString() : QStringLiteral("App ") + id;
}
bool writeJson(const QString &path, const QJsonDocument &doc, QString *error) {
    QSaveFile file(path);
    const auto bytes = doc.toJson();
    if (!file.open(QIODevice::WriteOnly) || file.write(bytes) != bytes.size() || !file.commit()) {
        if (error)
            *error = file.errorString();
        return false;
    }
    return true;
}
bool safeTree(const QString &path, QString *error, bool allowEmpty) {
    const QFileInfo root(path);
    if (!root.isDir() || linkedAncestor(path)) {
        if (error)
            *error = QStringLiteral("Invalid folder or linked directory: ") + path;
        return false;
    }
    QDirIterator it(path, QDir::AllEntries | QDir::NoDotAndDotDot | QDir::Hidden | QDir::System,
                    QDirIterator::Subdirectories);
    bool hasFiles = false;
    while (it.hasNext()) {
        it.next();
        const auto info = it.fileInfo();
        if (info.isSymLink() || info.isJunction()) {
            if (error)
                *error = QStringLiteral("Linked content is not supported: ") + info.filePath();
            return false;
        }
        if (info.isFile())
            hasFiles = true;
    }
    if (!hasFiles && !allowEmpty && error)
        *error = QStringLiteral("The item contains no files.");
    return hasFiles || allowEmpty;
}
bool linkedAncestor(QString path) {
    path = QDir::cleanPath(QFileInfo(path).absoluteFilePath());
    while (!path.isEmpty()) {
        QFileInfo info(path);
        if (info.isSymLink() || info.isJunction())
            return true;
        const QString parent = info.absolutePath();
        if (parent == path)
            break;
        path = parent;
    }
    return false;
}
bool copyTree(const QString &source, const QString &target, QString *error) {
    QString ignoredError;
    if (!error)
        error = &ignoredError;
    if (pathsOverlap(source, target) || linkedAncestor(target)) {
        *error = QStringLiteral("Source and destination folders overlap or contain directory links.");
        return false;
    }
    if (!safeTree(source, error))
        return false;
    if (!QDir().mkpath(target)) {
        *error = QStringLiteral("Could not create ") + target;
        return false;
    }
    const QDir src(source);
    QDirIterator it(source, QDir::AllEntries | QDir::NoDotAndDotDot | QDir::Hidden | QDir::System,
                    QDirIterator::Subdirectories);
    while (it.hasNext()) {
        it.next();
        const auto info = it.fileInfo();
        const QString dest = target + QLatin1Char('/') + src.relativeFilePath(info.filePath());
        if (info.isDir()) {
            if (!QDir().mkpath(dest)) {
                *error = QStringLiteral("Could not create ") + dest;
                return false;
            }
        } else if (!QFile::copy(info.filePath(), dest)) {
            *error = QStringLiteral("Could not copy ") + info.fileName() +
                     QStringLiteral(". Check free space and permissions.");
            return false;
        }
    }
    return true;
}

bool renamePath(const QString &from, const QString &to) {
    for (int attempt = 0;; ++attempt) {
        if (QDir().rename(from, to))
            return true;
        if (attempt == 9 || !QFileInfo::exists(from) || QFileInfo::exists(to))
            return false;
        QThread::msleep(300);
    }
}

qint64 directoryBytes(const QString &path) {
    qint64 bytes = 0;
    QDirIterator it(path, QDir::Files | QDir::Hidden | QDir::System, QDirIterator::Subdirectories);
    while (it.hasNext()) {
        it.next();
        bytes += it.fileInfo().size();
    }
    return bytes;
}

void removeSteamCopy(const QString &contentPath) {
    QDir(contentPath).removeRecursively();
    QDir app(QFileInfo(contentPath).absolutePath());
    const QString appId = app.dirName();
    if (app.cdUp() && app.cdUp())
        QFile::remove(app.filePath(QStringLiteral("appworkshop_%1.acf").arg(appId)));
}

bool pathsOverlap(const QString &first, const QString &second) {
    if (first.isEmpty() || second.isEmpty())
        return false;
    const auto contains = [](const QString &parent, const QString &child) {
        const QString relative = QDir(parent).relativeFilePath(QFileInfo(child).absoluteFilePath());
        return !QDir::isAbsolutePath(relative) && relative != QStringLiteral("..") &&
               !relative.startsWith(QStringLiteral("../"));
    };
    return contains(first, second) || contains(second, first);
}
