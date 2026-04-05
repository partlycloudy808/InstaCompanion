#pragma once

#include <QObject>
#include <QString>

class NavigationController : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QString currentPage READ currentPage WRITE setCurrentPage NOTIFY currentPageChanged)
public:
    explicit NavigationController(QObject *parent = nullptr) : QObject(parent) {}

    QString currentPage() const { return m_currentPage; }
    void setCurrentPage(const QString &page)
    {
        if (m_currentPage == page)
            return;
        m_currentPage = page;
        emit currentPageChanged();
    }

signals:
    void currentPageChanged();

private:
    QString m_currentPage {"Overview"};
};
