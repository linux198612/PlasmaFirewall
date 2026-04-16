#include "mainwindow.h"

#include <QCheckBox>
#include <QJsonDocument>
#include <QLabel>
#include <QLocalSocket>
#include <QPushButton>
#include <QVBoxLayout>
#include <QWidget>

namespace {
constexpr auto SOCKET_NAME = "/tmp/plasmafirewall.sock";
}

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent) {
    auto* central = new QWidget(this);
    auto* layout = new QVBoxLayout(central);

    m_blockIncoming = new QCheckBox("Block incoming traffic", central);
    m_blockIncoming->setChecked(true);

    m_blockOutgoing = new QCheckBox("Block outgoing traffic", central);

    auto* apply = new QPushButton("Apply policy", central);
    auto* refresh = new QPushButton("Refresh from daemon", central);
    m_status = new QLabel("Ready", central);

    layout->addWidget(m_blockIncoming);
    layout->addWidget(m_blockOutgoing);
    layout->addWidget(apply);
    layout->addWidget(refresh);
    layout->addWidget(m_status);

    setCentralWidget(central);
    setWindowTitle("Plasma Firewall");
    resize(360, 220);

    connect(apply, &QPushButton::clicked, this, &MainWindow::onApplyClicked);
    connect(refresh, &QPushButton::clicked, this, &MainWindow::onRefreshClicked);
}

void MainWindow::onApplyClicked() {
    pf::FirewallPolicy policy;
    policy.blockIncoming = m_blockIncoming->isChecked();
    policy.blockOutgoing = m_blockOutgoing->isChecked();

    const pf::DaemonMessage msg{"setPolicy", policy.toJson()};
    if (sendMessage(msg)) {
        setStatus("Policy updated.");
    }
}

void MainWindow::onRefreshClicked() {
    pf::DaemonMessage response;
    if (!sendMessage(pf::DaemonMessage{"getPolicy", {}}, &response)) {
        return;
    }

    if (response.type != "policy") {
        setStatus("Unexpected daemon response.");
        return;
    }

    const auto policy = pf::FirewallPolicy::fromJson(response.payload);
    m_blockIncoming->setChecked(policy.blockIncoming);
    m_blockOutgoing->setChecked(policy.blockOutgoing);
    setStatus("Policy refreshed from daemon.");
}

bool MainWindow::sendMessage(const pf::DaemonMessage& message, pf::DaemonMessage* response) {
    QLocalSocket socket;
    socket.connectToServer(QString::fromUtf8(SOCKET_NAME));
    if (!socket.waitForConnected(2000)) {
        setStatus("Cannot connect to daemon. Is plasmafirewalld running?");
        return false;
    }

    socket.write(QJsonDocument(message.toJson()).toJson(QJsonDocument::Compact));
    socket.flush();

    if (!socket.waitForReadyRead(3000)) {
        setStatus("Daemon did not respond.");
        return false;
    }

    const auto json = QJsonDocument::fromJson(socket.readAll());
    if (!json.isObject()) {
        setStatus("Invalid daemon response.");
        return false;
    }

    const auto obj = json.object();
    if (obj.contains("status") && obj.value("status").toString() == "error") {
        setStatus("Daemon error: " + obj.value("reason").toString());
        return false;
    }

    if (response != nullptr) {
        *response = pf::DaemonMessage::fromJson(obj);
    }

    return true;
}

void MainWindow::setStatus(const QString& text) {
    m_status->setText(text);
}
