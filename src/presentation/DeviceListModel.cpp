#include "DeviceListModel.h"

DeviceListModel::DeviceListModel(DeviceManager* dm, QObject *parent)
    : QAbstractListModel(parent), m_dm(dm)
{}

int DeviceListModel::rowCount(const QModelIndex &) const
{
    return m_dm ? m_dm->devices().size() : 0;
}

QVariant DeviceListModel::data(const QModelIndex &index, int role) const
{
    if (!m_dm || !index.isValid() || index.row() >= m_dm->devices().size())
        return {};
    if (role == NameRole)
        return m_dm->devices().at(index.row());
    return {};
}

QHash<int, QByteArray> DeviceListModel::roleNames() const
{
    return { {NameRole, "name"} };
}

void DeviceListModel::setDeviceManager(DeviceManager* dm)
{
    beginResetModel();
    m_dm = dm;
    endResetModel();
}
