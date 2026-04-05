#pragma once
#include <QAbstractListModel>
#include "infrastructure/DeviceManager.h"

class DeviceListModel : public QAbstractListModel
{
    Q_OBJECT
public:
    enum Roles { NameRole = Qt::UserRole + 1 };

    explicit DeviceListModel(DeviceManager* dm = nullptr, QObject *parent = nullptr);
    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role) const override;
    QHash<int,QByteArray> roleNames() const override;
    void setDeviceManager(DeviceManager* dm);

private:
    DeviceManager* m_dm {nullptr};
};
