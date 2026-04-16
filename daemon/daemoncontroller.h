#pragma once

#include "protocol.h"

#include <QLocalServer>
#include <QLocalSocket>
#include <QObject>
#include <QString>

class DaemonController : public QObject {
    Q_OBJECT
public:
    explicit DaemonController(QObject* parent = nullptr);
    bool start();

private slots:
    void onNewConnection();

private:
    void handleClient(QLocalSocket* socket);
    void applyPolicy(const pf::FirewallPolicy& policy) const;

    QLocalServer m_server;
    QString m_socketPath;
    pf::FirewallPolicy m_currentPolicy;
};
