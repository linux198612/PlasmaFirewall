#include "webfilterproxy.h"

#include <QRegularExpression>
#include <QTcpSocket>

WebFilterProxy::WebFilterProxy(QObject* parent)
    : QObject(parent) {
    connect(&m_server, &QTcpServer::newConnection, this, &WebFilterProxy::onNewConnection);
}

bool WebFilterProxy::start(quint16 port) {
    if (m_server.isListening()) {
        m_server.close();
    }

    if (!m_server.listen(QHostAddress::LocalHost, port)) {
        qCritical() << "WebFilterProxy failed to start:" << m_server.errorString();
        return false;
    }

    qInfo() << "WebFilterProxy listening on" << m_server.serverAddress().toString() << m_server.serverPort();
    return true;
}

void WebFilterProxy::setBlockedDomains(const QStringList& blockedDomains) {
    m_blockedDomains = blockedDomains;
}

void WebFilterProxy::onNewConnection() {
    while (auto* socket = m_server.nextPendingConnection()) {
        connect(socket, &QTcpSocket::disconnected, socket, &QTcpSocket::deleteLater);

        if (!socket->waitForReadyRead(5000)) {
            socket->disconnectFromHost();
            continue;
        }

        const auto requestData = socket->readAll();
        if (requestData.startsWith("CONNECT")) {
            sendNotSupported(socket);
            continue;
        }

        const auto host = extractHost(requestData);
        if (host.isEmpty()) {
            sendNotSupported(socket);
            continue;
        }

        if (isBlockedHost(host)) {
            sendBlockedPage(socket, host);
            continue;
        }

        const QByteArray response =
            "HTTP/1.1 200 OK\r\n"
            "Content-Type: text/html; charset=utf-8\r\n"
            "Connection: close\r\n\r\n"
            "<html><body><h2>Allowed by PlasmaFirewall web filter</h2>"
            "<p>This prototype only serves a local confirmation page for non-blocked hosts.</p>"
            "</body></html>";
        socket->write(response);
        socket->flush();
        socket->disconnectFromHost();
    }
}

QString WebFilterProxy::extractHost(const QByteArray& requestData) {
    const QString request = QString::fromUtf8(requestData);
    const auto lines = request.split("\r\n", Qt::SkipEmptyParts);

    for (const auto& line : lines) {
        if (line.startsWith("Host:", Qt::CaseInsensitive)) {
            auto host = line.mid(5).trimmed().toLower();
            const auto colonPos = host.indexOf(':');
            if (colonPos > 0) {
                host = host.left(colonPos);
            }
            return host;
        }
    }

    if (!lines.isEmpty()) {
        static const QRegularExpression re("^(GET|POST|PUT|DELETE|HEAD|OPTIONS)\\s+https?://([^/\\s:]+)");
        const auto match = re.match(lines.first());
        if (match.hasMatch()) {
            return match.captured(2).toLower();
        }
    }

    return {};
}

bool WebFilterProxy::isBlockedHost(const QString& host) const {
    const auto normalized = host.toLower();
    for (const auto& blocked : m_blockedDomains) {
        if (normalized == blocked || normalized.endsWith('.' + blocked)) {
            return true;
        }
    }

    return false;
}

void WebFilterProxy::sendBlockedPage(QTcpSocket* socket, const QString& host) const {
    const QByteArray body =
        QString("<html><body style='font-family:sans-serif;background:#101820;color:#f2f2f2'>"
                "<h1>🚫 Website blocked</h1>"
                "<p>The domain <b>%1</b> is blocked by PlasmaFirewall policy.</p>"
                "<p>Ez a weboldal blokkolva van a PlasmaFirewall szabályai szerint.</p>"
                "</body></html>")
            .arg(host)
            .toUtf8();

    QByteArray response;
    response += "HTTP/1.1 403 Forbidden\r\n";
    response += "Content-Type: text/html; charset=utf-8\r\n";
    response += "Connection: close\r\n";
    response += "Content-Length: " + QByteArray::number(body.size()) + "\r\n\r\n";
    response += body;

    socket->write(response);
    socket->flush();
    socket->disconnectFromHost();
}

void WebFilterProxy::sendNotSupported(QTcpSocket* socket) const {
    const QByteArray response =
        "HTTP/1.1 501 Not Implemented\r\n"
        "Content-Type: text/plain; charset=utf-8\r\n"
        "Connection: close\r\n\r\n"
        "This prototype proxy handles host-based filtering for HTTP requests."
        " Configure browser HTTP proxy and use HTTP pages for demo.";
    socket->write(response);
    socket->flush();
    socket->disconnectFromHost();
}
