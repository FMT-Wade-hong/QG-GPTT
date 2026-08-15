#include "FmtCorePlugin.h"

#include <QtCore/QApplicationStatic>
#include <QtCore/QCryptographicHash>
#include <QtCore/QSettings>

Q_APPLICATION_STATIC(FmtCorePlugin, _fmtCorePluginInstance);

namespace {
constexpr auto kDefaultUser = "FMT";
constexpr auto kDefaultPasswordHash = "3a1d51b59a66324841770b958b9f3f606fd2c2672395d3fbaa4bf68c374d967d";
constexpr auto kRememberedUserKey = "FMT/Login/RememberedUser";
}

FmtCorePlugin::FmtCorePlugin(QObject *parent)
    : QGCCorePlugin(parent)
{
    QSettings settings;
    _rememberedUser = settings.value(QString::fromLatin1(kRememberedUserKey), QString::fromLatin1(kDefaultUser)).toString();
}

QGCCorePlugin *FmtCorePlugin::instance()
{
    return _fmtCorePluginInstance();
}

QString FmtCorePlugin::brandImageIndoor() const
{
    return QStringLiteral("qrc:/fmt/fmt-logo.png");
}

QString FmtCorePlugin::brandImageOutdoor() const
{
    return QStringLiteral("qrc:/fmt/fmt-logo.png");
}

bool FmtCorePlugin::authenticate(const QString &userName, const QString &password, bool rememberUser)
{
    const bool validUser = userName.trimmed().compare(QString::fromLatin1(kDefaultUser), Qt::CaseInsensitive) == 0;
    const bool validPassword = _fixedTimeEquals(_passwordDigest(password), QByteArray(kDefaultPasswordHash));
    if (!validUser || !validPassword) {
        return false;
    }

    const QString nextRememberedUser = rememberUser ? QString::fromLatin1(kDefaultUser) : QString();
    QSettings settings;
    settings.setValue(QString::fromLatin1(kRememberedUserKey), nextRememberedUser);
    if (_rememberedUser != nextRememberedUser) {
        _rememberedUser = nextRememberedUser;
        emit rememberedUserChanged();
    }
    return true;
}

QByteArray FmtCorePlugin::_passwordDigest(const QString &password)
{
    return QCryptographicHash::hash(QByteArrayLiteral("FMT-QGC|") + password.toUtf8(), QCryptographicHash::Sha256).toHex();
}

bool FmtCorePlugin::_fixedTimeEquals(const QByteArray &left, const QByteArray &right)
{
    if (left.size() != right.size()) {
        return false;
    }

    unsigned char difference = 0;
    for (qsizetype index = 0; index < left.size(); ++index) {
        difference |= static_cast<unsigned char>(left.at(index) ^ right.at(index));
    }
    return difference == 0;
}
