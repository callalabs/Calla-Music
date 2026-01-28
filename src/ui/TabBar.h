#ifndef TABBAR_H
#define TABBAR_H

#include <QWidget>
#include <QPushButton>
#include <QHBoxLayout>

class TabBar : public QWidget {
    Q_OBJECT

public:
    explicit TabBar(QWidget* parent = nullptr);

    void setCurrentTab(int index);
    int currentTab() const { return m_currentTab; }

signals:
    void tabChanged(int index);

protected:
    void paintEvent(QPaintEvent* event) override;

private:
    void setupTab(QPushButton* btn, const QString& text);
    void updateTabStyles();

    QPushButton* m_playerTab;
    QPushButton* m_playlistTab;
    QPushButton* m_visualizationsTab;

    QVector<QPushButton*> m_tabs;
    int m_currentTab;
};

#endif // TABBAR_H
