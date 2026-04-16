#pragma once

#include "protocol.h"
#include "webfilterproxy.h"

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
    void applySettings();

    QLocalServer m_server;
    QString m_socketPath;
    pf::AppSettings m_settings;
    WebFilterProxy m_proxy;
};
