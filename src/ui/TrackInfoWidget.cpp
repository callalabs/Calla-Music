#include "TrackInfoWidget.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFont>

TrackInfoWidget::TrackInfoWidget(QWidget* parent)
    : QWidget(parent)
    , m_duration(0.0)
    , m_seeking(false)
{
    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(5, 10, 5, 5);
    mainLayout->setSpacing(10);

    // Track title - centered and bold, matching reference style
    m_titleLabel = new QLabel("No track playing", this);
    QFont titleFont = m_titleLabel->font();
    titleFont.setPointSize(12);
    titleFont.setBold(true);
    m_titleLabel->setFont(titleFont);
    m_titleLabel->setAlignment(Qt::AlignCenter);
    m_titleLabel->setStyleSheet(R"(
        QLabel {
            color: #c8c8c8;
            background: transparent;
            padding: 5px;
        }
    )");

    // Hidden labels for metadata (kept for compatibility)
    m_artistLabel = new QLabel("", this);
    m_artistLabel->hide();

    m_albumLabel = new QLabel("", this);
    m_albumLabel->hide();

    mainLayout->addWidget(m_titleLabel);

    // Progress section
    QHBoxLayout* progressLayout = new QHBoxLayout();
    progressLayout->setSpacing(10);
    progressLayout->setContentsMargins(0, 0, 0, 0);

    m_currentTimeLabel = new QLabel("0:00", this);
    m_currentTimeLabel->setFixedWidth(35);
    m_currentTimeLabel->setAlignment(Qt::AlignRight | Qt::AlignVCenter);
    m_currentTimeLabel->setStyleSheet(R"(
        QLabel {
            color: #888;
            font-size: 10px;
            background: transparent;
        }
    )");

    m_progressSlider = new QSlider(Qt::Horizontal, this);
    m_progressSlider->setRange(0, 1000);
    m_progressSlider->setValue(0);
    m_progressSlider->setCursor(Qt::PointingHandCursor);
    m_progressSlider->setStyleSheet(R"(
        QSlider::groove:horizontal {
            border: none;
            height: 5px;
            background: #333;
            border-radius: 2px;
        }
        QSlider::handle:horizontal {
            background: #4a9eff;
            border: none;
            width: 12px;
            height: 12px;
            margin: -4px 0;
            border-radius: 6px;
        }
        QSlider::handle:horizontal:hover {
            background: #6abfff;
        }
        QSlider::sub-page:horizontal {
            background: #2a82da;
            border-radius: 2px;
        }
        QSlider::add-page:horizontal {
            background: #333;
            border-radius: 2px;
        }
    )");
    connect(m_progressSlider, &QSlider::sliderPressed, this, &TrackInfoWidget::onSliderPressed);
    connect(m_progressSlider, &QSlider::sliderReleased, this, &TrackInfoWidget::onSliderReleased);
    connect(m_progressSlider, &QSlider::sliderMoved, this, &TrackInfoWidget::onSliderMoved);

    m_totalTimeLabel = new QLabel("0:00", this);
    m_totalTimeLabel->setFixedWidth(35);
    m_totalTimeLabel->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    m_totalTimeLabel->setStyleSheet(R"(
        QLabel {
            color: #888;
            font-size: 10px;
            background: transparent;
        }
    )");

    progressLayout->addWidget(m_currentTimeLabel);
    progressLayout->addWidget(m_progressSlider, 1);
    progressLayout->addWidget(m_totalTimeLabel);

    mainLayout->addLayout(progressLayout);
}

void TrackInfoWidget::setTrack(const Track& track) {
    m_titleLabel->setText(track.title().isEmpty() ? track.fileName() : track.title());
    m_artistLabel->setText(track.artist());
    m_albumLabel->setText(track.album());

    m_duration = track.duration();
    m_totalTimeLabel->setText(formatTime(m_duration));

    m_progressSlider->setValue(0);
    m_currentTimeLabel->setText("0:00");
}

void TrackInfoWidget::clearTrack() {
    m_titleLabel->setText("No track playing");
    m_artistLabel->setText("");
    m_albumLabel->setText("");
    m_duration = 0.0;
    m_totalTimeLabel->setText("0:00");
    m_currentTimeLabel->setText("0:00");
    m_progressSlider->setValue(0);
}

void TrackInfoWidget::setPosition(double position) {
    if (m_seeking) {
        return;
    }

    int sliderValue = static_cast<int>(position * 1000);
    m_progressSlider->setValue(sliderValue);

    double currentTime = position * m_duration;
    m_currentTimeLabel->setText(formatTime(currentTime));
}

void TrackInfoWidget::setDuration(double duration) {
    m_duration = duration;
    m_totalTimeLabel->setText(formatTime(duration));
}

void TrackInfoWidget::onSliderPressed() {
    m_seeking = true;
}

void TrackInfoWidget::onSliderReleased() {
    m_seeking = false;
    double position = m_progressSlider->value() / 1000.0;
    emit seekRequested(position);
}

void TrackInfoWidget::onSliderMoved(int value) {
    double currentTime = (value / 1000.0) * m_duration;
    m_currentTimeLabel->setText(formatTime(currentTime));
}

QString TrackInfoWidget::formatTime(double seconds) const {
    if (seconds < 0) {
        return "0:00";
    }

    int totalSeconds = static_cast<int>(seconds);
    int hours = totalSeconds / 3600;
    int minutes = (totalSeconds % 3600) / 60;
    int secs = totalSeconds % 60;

    if (hours > 0) {
        return QString("%1:%2:%3")
            .arg(hours)
            .arg(minutes, 2, 10, QChar('0'))
            .arg(secs, 2, 10, QChar('0'));
    }

    return QString("%1:%2")
        .arg(minutes)
        .arg(secs, 2, 10, QChar('0'));
}
