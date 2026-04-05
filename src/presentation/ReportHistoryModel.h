#pragma once
#include <QAbstractListModel>

class ReportHistoryModel : public QAbstractListModel
{
    Q_OBJECT
public:
    enum Roles { PathRole = Qt::UserRole + 1, TimestampRole };
    int rowCount(const QModelIndex & = QModelIndex()) const override { return 0; }
    QVariant data(const QModelIndex &, int) const override { return {}; }
    QHash<int,QByteArray> roleNames() const override { return {{PathRole, "path"}, {TimestampRole, "timestamp"}}; }
};
