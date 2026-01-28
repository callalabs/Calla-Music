#include "ControlBar.h"
#include <QHBoxLayout>
#include <QStyle>

ControlBar::ControlBar(QWidget* parent)
    : QWidget(parent)
    , m_state(PlaybackState::Stopped)
    , m_shuffleEnabled(false)
    , m_repeatMode(RepeatMode::None)
{
    QHBoxLayout* layout = new QHBoxLayout(this);
    layout->setContentsMargins(0, 5, 0, 5);
    layout->setSpacing(6);

    // Create buttons matching the reference image layout exactly
    // Shuffle - Previous - Play - Stop - Next - Repeat

    m_shuffleButton = new QPushButton(this);
    m_shuffleButton->setFixedSize(28, 28);
    m_shuffleButton->setCursor(Qt::PointingHandCursor);
    m_shuffleButton->setToolTip("Shuffle");
    m_shuffleButton->setCheckable(true);
    connect(m_shuffleButton, &QPushButton::clicked, this, &ControlBar::shuffleClicked);

    m_prevButton = new QPushButton(this);
    m_prevButton->setFixedSize(28, 28);
    m_prevButton->setCursor(Qt::PointingHandCursor);
    m_prevButton->setToolTip("Previous");
    connect(m_prevButton, &QPushButton::clicked, this, &ControlBar::previousClicked);

    m_playPauseButton = new QPushButton(this);
    m_playPauseButton->setFixedSize(32, 32);
    m_playPauseButton->setCursor(Qt::PointingHandCursor);
    m_playPauseButton->setToolTip("Play/Pause");
    connect(m_playPauseButton, &QPushButton::clicked, this, &ControlBar::playPauseClicked);

    m_stopButton = new QPushButton(this);
    m_stopButton->setFixedSize(28, 28);
    m_stopButton->setCursor(Qt::PointingHandCursor);
    m_stopButton->setToolTip("Stop");
    connect(m_stopButton, &QPushButton::clicked, this, &ControlBar::stopClicked);

    m_nextButton = new QPushButton(this);
    m_nextButton->setFixedSize(28, 28);
    m_nextButton->setCursor(Qt::PointingHandCursor);
    m_nextButton->setToolTip("Next");
    connect(m_nextButton, &QPushButton::clicked, this, &ControlBar::nextClicked);

    m_repeatButton = new QPushButton(this);
    m_repeatButton->setFixedSize(28, 28);
    m_repeatButton->setCursor(Qt::PointingHandCursor);
    m_repeatButton->setToolTip("Repeat");
    connect(m_repeatButton, &QPushButton::clicked, this, &ControlBar::repeatClicked);

    // Layout matching reference - centered buttons
    layout->addStretch();
    layout->addWidget(m_shuffleButton);
    layout->addWidget(m_prevButton);
    layout->addWidget(m_playPauseButton);
    layout->addWidget(m_stopButton);
    layout->addWidget(m_nextButton);
    layout->addWidget(m_repeatButton);
    layout->addStretch();

    // Set button styles and text
    updatePlayPauseButton();
    updateShuffleButton();
    updateRepeatButton();
    updateNavigationButtons();
}

void ControlBar::setPlaybackState(PlaybackState state) {
    m_state = state;
    updatePlayPauseButton();
}

void ControlBar::setShuffleEnabled(bool enabled) {
    m_shuffleEnabled = enabled;
    updateShuffleButton();
}

void ControlBar::setRepeatMode(RepeatMode mode) {
    m_repeatMode = mode;
    updateRepeatButton();
}

void ControlBar::updatePlayPauseButton() {
    // Simple outlined play triangle like in reference
    QString text = (m_state == PlaybackState::Playing) ? "▐▐" : "▷";
    QString tooltip = (m_state == PlaybackState::Playing) ? "Pause" : "Play";

    m_playPauseButton->setText(text);
    m_playPauseButton->setToolTip(tooltip);
    m_playPauseButton->setStyleSheet(R"(
        QPushButton {
            background: transparent;
            border: none;
            color: #888;
            font-size: 16px;
        }
        QPushButton:hover {
            color: #ccc;
        }
    )");
}

void ControlBar::updateShuffleButton() {
    m_shuffleButton->setChecked(m_shuffleEnabled);
    // Crossed arrows symbol like in reference (simple X shape)
    m_shuffleButton->setText("⤮");

    QString style;
    if (m_shuffleEnabled) {
        style = R"(
            QPushButton {
                background: transparent;
                border: none;
                color: #4a9eff;
                font-size: 14px;
            }
            QPushButton:hover {
                color: #6abfff;
            }
        )";
    } else {
        style = R"(
            QPushButton {
                background: transparent;
                border: none;
                color: #666;
                font-size: 14px;
            }
            QPushButton:hover {
                color: #999;
            }
        )";
    }
    m_shuffleButton->setStyleSheet(style);
}

void ControlBar::updateRepeatButton() {
    QString text;
    QString style;

    switch (m_repeatMode) {
        case RepeatMode::None:
            text = "↻";
            m_repeatButton->setToolTip("Repeat: Off");
            style = R"(
                QPushButton {
                    background: transparent;
                    border: none;
                    color: #666;
                    font-size: 14px;
                }
                QPushButton:hover {
                    color: #999;
                }
            )";
            break;
        case RepeatMode::All:
            text = "↻";
            m_repeatButton->setToolTip("Repeat: All");
            style = R"(
                QPushButton {
                    background: transparent;
                    border: none;
                    color: #4a9eff;
                    font-size: 14px;
                }
                QPushButton:hover {
                    color: #6abfff;
                }
            )";
            break;
        case RepeatMode::One:
            text = "↺";
            m_repeatButton->setToolTip("Repeat: One");
            style = R"(
                QPushButton {
                    background: transparent;
                    border: none;
                    color: #4a9eff;
                    font-size: 14px;
                }
                QPushButton:hover {
                    color: #6abfff;
                }
            )";
            break;
    }

    m_repeatButton->setText(text);
    m_repeatButton->setStyleSheet(style);
}

void ControlBar::updateNavigationButtons() {
    QString navButtonStyle = R"(
        QPushButton {
            background: transparent;
            border: none;
            color: #888;
            font-size: 14px;
        }
        QPushButton:hover {
            color: #ccc;
        }
    )";

    // Previous button - |◁ (simple outlined)
    m_prevButton->setText("⊲");
    m_prevButton->setStyleSheet(navButtonStyle);

    // Stop button - □ (simple square outline)
    m_stopButton->setText("□");
    m_stopButton->setStyleSheet(navButtonStyle);

    // Next button - ▷| (simple outlined)
    m_nextButton->setText("⊳");
    m_nextButton->setStyleSheet(navButtonStyle);
}
