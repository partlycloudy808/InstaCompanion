#pragma once
#include <QAbstractListModel>

class DiagnosticsIssueListModel : public QAbstractListModel
{
    Q_OBJECT
public:
    enum Roles { TitleRole = Qt::UserRole + 1, DetailRole };
    DiagnosticsIssueListModel(QObject *parent = nullptr) : QAbstractListModel(parent) {}
    int rowCount(const QModelIndex & = QModelIndex()) const override { return 0; }
    QVariant data(const QModelIndex &, int) const override { return {}; }
    QHash<int,QByteArray> roleNames() const override { return {{TitleRole, "title"}, {DetailRole, "detail"}}; }
};
