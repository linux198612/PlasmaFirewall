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

    qInfo() << "plasmafirewalld started. Socket:" << m_socketPath;
    applyPolicy(m_currentPolicy);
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
    if (message.type == "setPolicy") {
        m_currentPolicy = pf::FirewallPolicy::fromJson(message.payload);
        applyPolicy(m_currentPolicy);
        socket->write("{\"status\":\"ok\"}");
    } else if (message.type == "getPolicy") {
        const pf::DaemonMessage response{"policy", m_currentPolicy.toJson()};
        socket->write(QJsonDocument(response.toJson()).toJson(QJsonDocument::Compact));
    } else {
        socket->write("{\"status\":\"error\",\"reason\":\"unknown-command\"}");
    }

    socket->flush();
    socket->disconnectFromServer();
}

void DaemonController::applyPolicy(const pf::FirewallPolicy& policy) const {
    // NOTE: Intentionally kept as a stub in this initial scaffold.
    // Production implementation should call nftables/iptables securely.
    qInfo() << "Policy staged. Incoming blocked:" << policy.blockIncoming
            << ", outgoing blocked:" << policy.blockOutgoing;
}
