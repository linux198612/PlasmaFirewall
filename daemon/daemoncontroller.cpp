#include "daemoncontroller.h"

#include <QJsonDocument>

namespace {
constexpr auto SOCKET_NAME = "/tmp/plasmafirewall.sock";
}

DaemonController::DaemonController(QObject* parent)
    : QObject(parent), m_socketPath(QString::fromUtf8(SOCKET_NAME)) {
    connect(&m_server, &QLocalServer::newConnection, this, &DaemonController::onNewConnection);
}

bool DaemonController::start() {
    QLocalServer::removeServer(m_socketPath);
    if (!m_server.listen(m_socketPath)) {
        qCritical() << "Unable to listen on" << m_socketPath << m_server.errorString();
        return false;
    }

    applySettings();
    qInfo() << "plasmafirewalld started. IPC socket:" << m_socketPath;
    return true;
}

void DaemonController::onNewConnection() {
    while (auto* socket = m_server.nextPendingConnection()) {
        connect(socket, &QLocalSocket::disconnected, socket, &QLocalSocket::deleteLater);
        handleClient(socket);
    }
}

void DaemonController::handleClient(QLocalSocket* socket) {
    if (!socket->waitForReadyRead(3000)) {
        return;
    }

    const auto json = QJsonDocument::fromJson(socket->readAll());
    if (!json.isObject()) {
        socket->write("{\"status\":\"error\",\"reason\":\"invalid-json\"}");
        socket->flush();
        socket->disconnectFromServer();
        return;
    }

    const auto message = pf::DaemonMessage::fromJson(json.object());

    if (message.type == "getSettings") {
        pf::DaemonMessage response{"settings", pf::settingsToJson(m_settings)};
        socket->write(QJsonDocument(response.toJson()).toJson(QJsonDocument::Compact));
    } else if (message.type == "setSettings") {
        m_settings = pf::settingsFromJson(message.payload);
        applySettings();
        socket->write("{\"status\":\"ok\"}");
    } else if (message.type == "addBlockedDomain") {
        const auto domain = message.payload.value("domain").toString().trimmed().toLower();
        if (!domain.isEmpty() && !m_settings.blockedDomains.contains(domain)) {
            m_settings.blockedDomains.append(domain);
            applySettings();
        }
        socket->write("{\"status\":\"ok\"}");
    } else if (message.type == "removeBlockedDomain") {
        const auto domain = message.payload.value("domain").toString().trimmed().toLower();
        m_settings.blockedDomains.removeAll(domain);
        applySettings();
        socket->write("{\"status\":\"ok\"}");
    } else {
        socket->write("{\"status\":\"error\",\"reason\":\"unknown-command\"}");
    }

    socket->flush();
    socket->disconnectFromServer();
}

void DaemonController::applySettings() {
    m_settings.blockedDomains.removeDuplicates();
    m_proxy.setBlockedDomains(m_settings.blockedDomains);

    if (!m_proxy.start(static_cast<quint16>(m_settings.proxyPort))) {
        qWarning() << "Failed to start web filter proxy on port" << m_settings.proxyPort;
    }

    qInfo() << "Settings applied. incomingBlocked=" << m_settings.blockIncoming
            << " outgoingBlocked=" << m_settings.blockOutgoing
            << " blockedDomains=" << m_settings.blockedDomains.size()
            << " proxyPort=" << m_settings.proxyPort;
}
