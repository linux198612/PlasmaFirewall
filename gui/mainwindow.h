#pragma once

#include "protocol.h"

#include <QMainWindow>

class QCheckBox;
class QPushButton;
class QLabel;

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    explicit MainWindow(QWidget* parent = nullptr);

private slots:
    void onApplyClicked();
    void onRefreshClicked();

private:
    bool sendMessage(const pf::DaemonMessage& message, pf::DaemonMessage* response = nullptr);
    void setStatus(const QString& text);

    QCheckBox* m_blockIncoming = nullptr;
    QCheckBox* m_blockOutgoing = nullptr;
    QLabel* m_status = nullptr;
};
