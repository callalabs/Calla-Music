#include "TabBar.h"
#include <QPainter>
#include <QLinearGradient>

TabBar::TabBar(QWidget* parent)
    : QWidget(parent)
    , m_currentTab(0)
{
    setFixedHeight(32);

    QHBoxLayout* layout = new QHBoxLayout(this);
    layout->setContentsMargins(5, 0, 5, 0);
    layout->setSpacing(0);

    m_playerTab = new QPushButton("Player", this);
    m_playlistTab = new QPushButton("Playlist", this);
    m_visualizationsTab = new QPushButton("Visualizations", this);

    m_tabs = {m_playerTab, m_playlistTab, m_visualizationsTab};

    for (int i = 0; i < m_tabs.size(); ++i) {
        setupTab(m_tabs[i], m_tabs[i]->text());
        layout->addWidget(m_tabs[i]);
        connect(m_tabs[i], &QPushButton::clicked, [this, i]() {
            setCurrentTab(i);
            emit tabChanged(i);
        });
    }

    layout->addStretch();

    updateTabStyles();
}

void TabBar::paintEvent(QPaintEvent* event) {
    Q_UNUSED(event);
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);

    // Draw background
    painter.fillRect(rect(), QColor(22, 24, 26));

    // Draw bottom border
    QPen borderPen(QColor(10, 50, 80, 80));
    borderPen.setWidth(1);
    painter.setPen(borderPen);
    painter.drawLine(0, height() - 1, width(), height() - 1);
}

void TabBar::setupTab(QPushButton* btn, const QString& text) {
    btn->setText(text);
    btn->setFixedHeight(32);
    btn->setMinimumWidth(50);
    btn->setCursor(Qt::PointingHandCursor);
    btn->setFlat(true);
}

void TabBar::setCurrentTab(int index) {
    if (index >= 0 && index < m_tabs.size()) {
        m_currentTab = index;
        updateTabStyles();
    }
}

void TabBar::updateTabStyles() {
    QString activeStyle = R"(
        QPushButton {
            background-color: transparent;
            border: none;
            border-bottom: 2px solid #4a9eff;
            color: #4a9eff;
            font-size: 10px;
            font-weight: bold;
            padding: 6px 10px;
            margin-bottom: 0px;
        }
        QPushButton:hover {
            color: #6abfff;
            border-bottom-color: #6abfff;
        }
    )";

    QString inactiveStyle = R"(
        QPushButton {
            background-color: transparent;
            border: none;
            border-bottom: 2px solid transparent;
            color: #666;
            font-size: 10px;
            padding: 6px 10px;
            margin-bottom: 0px;
        }
        QPushButton:hover {
            color: #999;
            border-bottom: 2px solid #333;
        }
    )";

    for (int i = 0; i < m_tabs.size(); ++i) {
        m_tabs[i]->setStyleSheet(i == m_currentTab ? activeStyle : inactiveStyle);
    }
}
