#include "SideBar.h"
#include <QPainter>
#include <QLinearGradient>
#include <QPainterPath>

SideBar::SideBar(QWidget* parent)
    : QWidget(parent)
    , m_activeIndex(1)  // Music button is active by default
{
    setFixedWidth(55);
    setMinimumHeight(300);

    QVBoxLayout* layout = new QVBoxLayout(this);
    layout->setContentsMargins(6, 10, 6, 10);
    layout->setSpacing(8);

    // Create icon buttons matching reference exactly
    m_faceButton = new QPushButton(this);
    m_musicButton = new QPushButton(this);
    m_listButton = new QPushButton(this);

    m_buttons = {m_faceButton, m_musicButton, m_listButton};

    for (auto* btn : m_buttons) {
        btn->setFixedSize(42, 42);
        btn->setCursor(Qt::PointingHandCursor);
        btn->setFlat(true);
    }

    layout->addWidget(m_faceButton);
    layout->addWidget(m_musicButton);
    layout->addWidget(m_listButton);
    layout->addStretch();

    // Connect signals
    for (int i = 0; i < m_buttons.size(); ++i) {
        connect(m_buttons[i], &QPushButton::clicked, [this, i]() {
            setActiveButton(i);
            emit buttonClicked(i);
        });
    }

    updateButtonStyles();
}

void SideBar::paintEvent(QPaintEvent* event) {
    Q_UNUSED(event);
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);

    // Dark background
    painter.fillRect(rect(), QColor(18, 18, 20));

    // Draw cyan glow line on right edge
    QLinearGradient glowGradient(width() - 3, 0, width(), 0);
    glowGradient.setColorAt(0, QColor(0, 80, 120, 0));
    glowGradient.setColorAt(0.5, QColor(0, 150, 200, 60));
    glowGradient.setColorAt(1, QColor(0, 200, 255, 100));
    painter.fillRect(width() - 2, 0, 2, height(), glowGradient);
}

void SideBar::setupButton(QPushButton* btn, const QString& iconPath, const QString& tooltip, bool isActive) {
    Q_UNUSED(iconPath);
    Q_UNUSED(isActive);
    Q_UNUSED(tooltip);
    btn->setFixedSize(42, 42);
    btn->setCursor(Qt::PointingHandCursor);
    btn->setFlat(true);
}

void SideBar::setActiveButton(int index) {
    if (index >= 0 && index < m_buttons.size()) {
        m_activeIndex = index;
        updateButtonStyles();
    }
}

void SideBar::updateButtonStyles() {
    // Simple text icons that match the reference image style
    QStringList icons = {
        "👽",   // Alien head for profile
        "♪",    // Music note
        "☰"     // Grid/menu lines
    };

    QString inactiveStyle = R"(
        QPushButton {
            background-color: #252628;
            border: 1px solid #333538;
            border-radius: 6px;
            color: #555;
            font-size: 18px;
        }
        QPushButton:hover {
            background-color: #2a2c2e;
            border-color: #404245;
            color: #888;
        }
    )";

    QString activeStyle = R"(
        QPushButton {
            background-color: qlineargradient(x1:0, y1:0, x2:1, y2:1,
                stop:0 #0d2535, stop:1 #0a1a28);
            border: 1px solid #1a5a8a;
            border-radius: 6px;
            color: #4a9eff;
            font-size: 18px;
        }
        QPushButton:hover {
            background-color: qlineargradient(x1:0, y1:0, x2:1, y2:1,
                stop:0 #103040, stop:1 #0d2030);
            border-color: #2a6a9a;
        }
    )";

    for (int i = 0; i < m_buttons.size(); ++i) {
        m_buttons[i]->setText(icons[i]);
        m_buttons[i]->setStyleSheet(i == m_activeIndex ? activeStyle : inactiveStyle);
    }
}
