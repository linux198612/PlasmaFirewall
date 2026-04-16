#pragma once

#include <QJsonObject>
#include <QString>

namespace pf {

struct FirewallPolicy {
    bool blockIncoming = true;
    bool blockOutgoing = false;

    QJsonObject toJson() const;
    static FirewallPolicy fromJson(const QJsonObject& obj);
};

struct DaemonMessage {
    QString type;
    QJsonObject payload;

    QJsonObject toJson() const;
    static DaemonMessage fromJson(const QJsonObject& obj);
};

} // namespace pf
