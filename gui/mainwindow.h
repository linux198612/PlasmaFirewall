#pragma once

#include "protocol.h"

#include <QMainWindow>

class QCheckBox;

class QComboBox;
class QGroupBox;
class QHBoxLayout;
class QLabel;
class QLineEdit;
class QListWidget;
class QPushButton;
class QSpinBox;
class QTabWidget;

class QPushButton;
class QLabel;


class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    explicit MainWindow(QWidget* parent = nullptr);

private slots:

    void onSaveSettingsClicked();
    void onLoadSettingsClicked();
    void onAddDomainClicked();
    void onRemoveDomainClicked();
    void onLanguageChanged();

private:
    enum class UiLanguage { English, Hungarian };

    bool sendMessage(const pf::DaemonMessage& message, pf::DaemonMessage* response = nullptr);
    void setStatus(const QString& text);
    void refreshUiText();
    QString trKey(const QString& key) const;
    void applySettingsToForm(const pf::AppSettings& settings);
    pf::AppSettings readSettingsFromForm() const;

    UiLanguage m_language = UiLanguage::Hungarian;

    QTabWidget* m_tabs = nullptr;

    // General tab
    QLabel* m_titleLabel = nullptr;
    QLabel* m_subTitleLabel = nullptr;
    QComboBox* m_languageSelect = nullptr;
    QCheckBox* m_blockIncoming = nullptr;
    QCheckBox* m_blockOutgoing = nullptr;
    QSpinBox* m_proxyPort = nullptr;

    // Web filter tab
    QLabel* m_domainInputLabel = nullptr;
    QLineEdit* m_domainInput = nullptr;
    QListWidget* m_domainList = nullptr;

    // Actions
    QPushButton* m_loadBtn = nullptr;
    QPushButton* m_saveBtn = nullptr;
    QPushButton* m_addDomainBtn = nullptr;
    QPushButton* m_removeDomainBtn = nullptr;

    void onApplyClicked();
    void onRefreshClicked();

private:
    bool sendMessage(const pf::DaemonMessage& message, pf::DaemonMessage* response = nullptr);
    void setStatus(const QString& text);

    QCheckBox* m_blockIncoming = nullptr;
    QCheckBox* m_blockOutgoing = nullptr;

    QLabel* m_status = nullptr;
};
