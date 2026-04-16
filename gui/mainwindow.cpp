#include "mainwindow.h"

#include <QCheckBox>

#include <QComboBox>
#include <QFrame>
#include <QHBoxLayout>
#include <QJsonDocument>
#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QLocalSocket>
#include <QMap>
#include <QPushButton>
#include <QSpinBox>
#include <QTabWidget>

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

    auto* root = new QVBoxLayout(central);
    root->setContentsMargins(16, 16, 16, 16);
    root->setSpacing(12);

    auto* header = new QFrame(central);
    header->setStyleSheet("QFrame { background: #1f2937; border-radius: 12px; padding: 10px; }"
                          "QLabel { color: #f8fafc; }");
    auto* headerLayout = new QVBoxLayout(header);
    m_titleLabel = new QLabel(header);
    m_titleLabel->setStyleSheet("font-size: 22px; font-weight: 700;");
    m_subTitleLabel = new QLabel(header);

    auto* langRow = new QHBoxLayout();
    m_languageSelect = new QComboBox(header);
    m_languageSelect->addItem("Magyar");
    m_languageSelect->addItem("English");
    langRow->addStretch();
    langRow->addWidget(m_languageSelect);

    headerLayout->addLayout(langRow);
    headerLayout->addWidget(m_titleLabel);
    headerLayout->addWidget(m_subTitleLabel);

    m_tabs = new QTabWidget(central);

    auto* generalTab = new QWidget(m_tabs);
    auto* generalLayout = new QVBoxLayout(generalTab);
    m_blockIncoming = new QCheckBox(generalTab);
    m_blockOutgoing = new QCheckBox(generalTab);

    auto* proxyRow = new QHBoxLayout();
    auto* proxyLabel = new QLabel(generalTab);
    proxyLabel->setObjectName("proxyLabel");
    m_proxyPort = new QSpinBox(generalTab);
    m_proxyPort->setRange(1024, 65535);
    m_proxyPort->setValue(8080);
    proxyRow->addWidget(proxyLabel);
    proxyRow->addWidget(m_proxyPort);
    proxyRow->addStretch();

    generalLayout->addWidget(m_blockIncoming);
    generalLayout->addWidget(m_blockOutgoing);
    generalLayout->addLayout(proxyRow);
    generalLayout->addStretch();

    auto* webFilterTab = new QWidget(m_tabs);
    auto* filterLayout = new QVBoxLayout(webFilterTab);
    m_domainInputLabel = new QLabel(webFilterTab);
    m_domainInput = new QLineEdit(webFilterTab);
    m_domainList = new QListWidget(webFilterTab);

    auto* domainBtnRow = new QHBoxLayout();
    m_addDomainBtn = new QPushButton(webFilterTab);
    m_removeDomainBtn = new QPushButton(webFilterTab);
    domainBtnRow->addWidget(m_addDomainBtn);
    domainBtnRow->addWidget(m_removeDomainBtn);

    filterLayout->addWidget(m_domainInputLabel);
    filterLayout->addWidget(m_domainInput);
    filterLayout->addLayout(domainBtnRow);
    filterLayout->addWidget(m_domainList);

    m_tabs->addTab(generalTab, "");
    m_tabs->addTab(webFilterTab, "");

    auto* actions = new QHBoxLayout();
    m_loadBtn = new QPushButton(central);
    m_saveBtn = new QPushButton(central);
    actions->addWidget(m_loadBtn);
    actions->addWidget(m_saveBtn);
    actions->addStretch();

    m_status = new QLabel(central);
    m_status->setStyleSheet("color: #334155; font-weight: 600;");

    root->addWidget(header);
    root->addWidget(m_tabs);
    root->addLayout(actions);
    root->addWidget(m_status);

    setCentralWidget(central);
    resize(760, 560);

    connect(m_saveBtn, &QPushButton::clicked, this, &MainWindow::onSaveSettingsClicked);
    connect(m_loadBtn, &QPushButton::clicked, this, &MainWindow::onLoadSettingsClicked);
    connect(m_addDomainBtn, &QPushButton::clicked, this, &MainWindow::onAddDomainClicked);
    connect(m_removeDomainBtn, &QPushButton::clicked, this, &MainWindow::onRemoveDomainClicked);
    connect(m_languageSelect, &QComboBox::currentIndexChanged, this, &MainWindow::onLanguageChanged);

    refreshUiText();
    onLoadSettingsClicked();
}

void MainWindow::onSaveSettingsClicked() {
    const auto settings = readSettingsFromForm();
    if (!sendMessage(pf::DaemonMessage{"setSettings", pf::settingsToJson(settings)})) {
        return;
    }

    setStatus(trKey("status_saved"));
}

void MainWindow::onLoadSettingsClicked() {
    pf::DaemonMessage response;
    if (!sendMessage(pf::DaemonMessage{"getSettings", {}}, &response)) {
        return;
    }

    if (response.type != "settings") {
        setStatus(trKey("status_bad_response"));
        return;
    }

    applySettingsToForm(pf::settingsFromJson(response.payload));
    setStatus(trKey("status_loaded"));
}

void MainWindow::onAddDomainClicked() {
    const auto domain = m_domainInput->text().trimmed().toLower();
    if (domain.isEmpty()) {
        setStatus(trKey("status_domain_empty"));
        return;
    }

    if (!sendMessage(pf::DaemonMessage{"addBlockedDomain", QJsonObject{{"domain", domain}}})) {
        return;
    }

    if (m_domainList->findItems(domain, Qt::MatchExactly).isEmpty()) {
        m_domainList->addItem(domain);
    }

    m_domainInput->clear();
    setStatus(trKey("status_domain_added"));
}

void MainWindow::onRemoveDomainClicked() {
    auto* item = m_domainList->currentItem();
    if (item == nullptr) {
        setStatus(trKey("status_select_domain"));
        return;
    }

    const auto domain = item->text();
    if (!sendMessage(pf::DaemonMessage{"removeBlockedDomain", QJsonObject{{"domain", domain}}})) {
        return;
    }

    delete m_domainList->takeItem(m_domainList->row(item));
    setStatus(trKey("status_domain_removed"));
}

void MainWindow::onLanguageChanged() {
    m_language = (m_languageSelect->currentIndex() == 0) ? UiLanguage::Hungarian : UiLanguage::English;
    refreshUiText();
=======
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

        setStatus(trKey("status_no_daemon"));

        setStatus("Cannot connect to daemon. Is plasmafirewalld running?");

        return false;
    }

    socket.write(QJsonDocument(message.toJson()).toJson(QJsonDocument::Compact));
    socket.flush();

    if (!socket.waitForReadyRead(3000)) {

        setStatus(trKey("status_timeout"));

        setStatus("Daemon did not respond.");

        return false;
    }

    const auto json = QJsonDocument::fromJson(socket.readAll());
    if (!json.isObject()) {

        setStatus(trKey("status_invalid_json"));

        setStatus("Invalid daemon response.");

        return false;
    }

    const auto obj = json.object();
    if (obj.contains("status") && obj.value("status").toString() == "error") {

        setStatus(trKey("status_daemon_error") + ": " + obj.value("reason").toString());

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


void MainWindow::refreshUiText() {
    setWindowTitle(trKey("window_title"));
    m_titleLabel->setText(trKey("header_title"));
    m_subTitleLabel->setText(trKey("header_subtitle"));
    m_blockIncoming->setText(trKey("block_incoming"));
    m_blockOutgoing->setText(trKey("block_outgoing"));
    m_domainInputLabel->setText(trKey("domain_label"));

    if (auto* proxyLabel = findChild<QLabel*>("proxyLabel")) {
        proxyLabel->setText(trKey("proxy_port"));
    }

    m_tabs->setTabText(0, trKey("tab_general"));
    m_tabs->setTabText(1, trKey("tab_web"));

    m_loadBtn->setText(trKey("btn_load"));
    m_saveBtn->setText(trKey("btn_save"));
    m_addDomainBtn->setText(trKey("btn_add_domain"));
    m_removeDomainBtn->setText(trKey("btn_remove_domain"));

    if (m_status->text().isEmpty() || m_status->text() == "Ready") {
        m_status->setText(trKey("status_ready"));
    }
}

QString MainWindow::trKey(const QString& key) const {
    static const QMap<QString, QString> hu{{"window_title", "Plasma Firewall - Kezelő"},
                                           {"header_title", "Plasma Firewall"},
                                           {"header_subtitle", "Saját tűzfal + weboldal szűrés"},
                                           {"tab_general", "Általános"},
                                           {"tab_web", "Webszűrés"},
                                           {"block_incoming", "Bejövő forgalom blokkolása"},
                                           {"block_outgoing", "Kimenő forgalom blokkolása"},
                                           {"proxy_port", "Proxy port:"},
                                           {"domain_label", "Tiltandó domain (pl. facebook.com):"},
                                           {"btn_load", "Betöltés daemonból"},
                                           {"btn_save", "Mentés daemonba"},
                                           {"btn_add_domain", "Domain hozzáadása"},
                                           {"btn_remove_domain", "Kijelölt törlése"},
                                           {"status_ready", "Kész"},
                                           {"status_saved", "Beállítások mentve."},
                                           {"status_loaded", "Beállítások betöltve."},
                                           {"status_bad_response", "Váratlan daemon válasz."},
                                           {"status_domain_empty", "Adj meg egy domaint."},
                                           {"status_domain_added", "Domain hozzáadva."},
                                           {"status_select_domain", "Válassz domaint a listából."},
                                           {"status_domain_removed", "Domain törölve."},
                                           {"status_no_daemon", "Nincs kapcsolat a daemonnal."},
                                           {"status_timeout", "A daemon nem válaszol."},
                                           {"status_invalid_json", "Érvénytelen válasz a daemontól."},
                                           {"status_daemon_error", "Daemon hiba"}};

    static const QMap<QString, QString> en{{"window_title", "Plasma Firewall - Console"},
                                           {"header_title", "Plasma Firewall"},
                                           {"header_subtitle", "Custom firewall + website filtering"},
                                           {"tab_general", "General"},
                                           {"tab_web", "Web Filter"},
                                           {"block_incoming", "Block incoming traffic"},
                                           {"block_outgoing", "Block outgoing traffic"},
                                           {"proxy_port", "Proxy port:"},
                                           {"domain_label", "Blocked domain (e.g. facebook.com):"},
                                           {"btn_load", "Load from daemon"},
                                           {"btn_save", "Save to daemon"},
                                           {"btn_add_domain", "Add domain"},
                                           {"btn_remove_domain", "Remove selected"},
                                           {"status_ready", "Ready"},
                                           {"status_saved", "Settings saved."},
                                           {"status_loaded", "Settings loaded."},
                                           {"status_bad_response", "Unexpected daemon response."},
                                           {"status_domain_empty", "Please provide a domain."},
                                           {"status_domain_added", "Domain added."},
                                           {"status_select_domain", "Select a domain from the list."},
                                           {"status_domain_removed", "Domain removed."},
                                           {"status_no_daemon", "Cannot connect to daemon."},
                                           {"status_timeout", "Daemon did not respond."},
                                           {"status_invalid_json", "Invalid daemon response."},
                                           {"status_daemon_error", "Daemon error"}};

    if (m_language == UiLanguage::Hungarian) {
        return hu.value(key, key);
    }
    return en.value(key, key);
}

void MainWindow::applySettingsToForm(const pf::AppSettings& settings) {
    m_blockIncoming->setChecked(settings.blockIncoming);
    m_blockOutgoing->setChecked(settings.blockOutgoing);
    m_proxyPort->setValue(settings.proxyPort);

    m_domainList->clear();
    for (const auto& domain : settings.blockedDomains) {
        m_domainList->addItem(domain);
    }
}

pf::AppSettings MainWindow::readSettingsFromForm() const {
    pf::AppSettings settings;
    settings.blockIncoming = m_blockIncoming->isChecked();
    settings.blockOutgoing = m_blockOutgoing->isChecked();
    settings.proxyPort = m_proxyPort->value();

    for (int i = 0; i < m_domainList->count(); ++i) {
        settings.blockedDomains.append(m_domainList->item(i)->text().trimmed().toLower());
    }

    settings.blockedDomains.removeDuplicates();
    return settings;
}

