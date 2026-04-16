#pragma once

#include <QStringList>
#include <QTcpServer>

class QNetworkAccessManager;
class QTcpSocket;

class WebFilterProxy : public QObject {
    Q_OBJECT
public:
    explicit WebFilterProxy(QObject* parent = nullptr);

    bool start(quint16 port);
    void setBlockedDomains(const QStringList& blockedDomains);

private slots:
    void onNewConnection();

private:
    static QString extractHost(const QByteArray& requestData);
    bool isBlockedHost(const QString& host) const;
    void sendBlockedPage(QTcpSocket* socket, const QString& host) const;
    void sendNotSupported(QTcpSocket* socket) const;

    QTcpServer m_server;
    QStringList m_blockedDomains;
};
