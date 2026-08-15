#pragma once

#include "QGCCorePlugin.h"

class FmtCorePlugin : public QGCCorePlugin
{
    Q_OBJECT
    Q_PROPERTY(QString rememberedUser READ rememberedUser NOTIFY rememberedUserChanged)

public:
    explicit FmtCorePlugin(QObject *parent = nullptr);

    static QGCCorePlugin *instance();

    QString rememberedUser() const { return _rememberedUser; }
    QString brandImageIndoor() const final;
    QString brandImageOutdoor() const final;

    Q_INVOKABLE bool authenticate(const QString &userName, const QString &password, bool rememberUser);

signals:
    void rememberedUserChanged();

private:
    static QByteArray _passwordDigest(const QString &password);
    static bool _fixedTimeEquals(const QByteArray &left, const QByteArray &right);

    QString _rememberedUser;
};

