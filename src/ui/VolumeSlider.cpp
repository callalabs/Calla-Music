#include "VolumeSlider.h"
#include <QHBoxLayout>
#include <QStyle>

VolumeSlider::VolumeSlider(QWidget* parent)
    : QWidget(parent)
    , m_previousVolume(51)
    , m_muted(false)
{
    QHBoxLayout* layout = new QHBoxLayout(this);
    layout->setContentsMargins(0, 0, 5, 0);
    layout->setSpacing(5);

    // Mute button - simple speaker icon
    m_muteButton = new QPushButton(this);
    m_muteButton->setFixedSize(24, 24);
    m_muteButton->setFlat(true);
    m_muteButton->setCursor(Qt::PointingHandCursor);
    m_muteButton->setToolTip("Mute/Unmute");
    m_muteButton->setStyleSheet(R"(
        QPushButton {
            background: transparent;
            border: none;
            color: #888;
            font-size: 12px;
        }
        QPushButton:hover {
            color: #ccc;
        }
    )");
    connect(m_muteButton, &QPushButton::clicked, this, &VolumeSlider::toggleMute);

    // Volume slider - styled to match reference (blue fill, gray background)
    m_slider = new QSlider(Qt::Horizontal, this);
    m_slider->setRange(0, 100);
    m_slider->setValue(51);  // 51% as shown in reference
    m_slider->setFixedWidth(80);
    m_slider->setCursor(Qt::PointingHandCursor);
    m_slider->setStyleSheet(R"(
        QSlider::groove:horizontal {
            border: none;
            height: 6px;
            background: #333;
            border-radius: 3px;
        }
        QSlider::handle:horizontal {
            background: #aaa;
            border: none;
            width: 12px;
            height: 12px;
            margin: -3px 0;
            border-radius: 6px;
        }
        QSlider::handle:horizontal:hover {
            background: #ccc;
        }
        QSlider::sub-page:horizontal {
            background: #2a82da;
            border-radius: 3px;
        }
        QSlider::add-page:horizontal {
            background: #333;
            border-radius: 3px;
        }
    )");
    connect(m_slider, &QSlider::valueChanged, this, &VolumeSlider::onSliderValueChanged);

    // Volume label
    m_volumeLabel = new QLabel("51%", this);
    m_volumeLabel->setFixedWidth(32);
    m_volumeLabel->setAlignment(Qt::AlignRight | Qt::AlignVCenter);
    m_volumeLabel->setStyleSheet(R"(
        QLabel {
            color: #888;
            font-size: 11px;
            background: transparent;
        }
    )");

    layout->addWidget(m_muteButton);
    layout->addWidget(m_slider);
    layout->addWidget(m_volumeLabel);

    updateMuteButton();
}

int VolumeSlider::volume() const {
    return m_slider->value();
}

bool VolumeSlider::isMuted() const {
    return m_muted;
}

void VolumeSlider::setVolume(int volume) {
    m_slider->setValue(qBound(0, volume, 100));
}

void VolumeSlider::setMuted(bool muted) {
    if (m_muted == muted) {
        return;
    }

    m_muted = muted;
    updateMuteButton();

    if (muted) {
        m_previousVolume = m_slider->value();
        emit volumeChanged(0);
    } else {
        emit volumeChanged(m_slider->value());
    }

    emit mutedChanged(muted);
}

void VolumeSlider::toggleMute() {
    setMuted(!m_muted);
}

void VolumeSlider::onSliderValueChanged(int value) {
    m_volumeLabel->setText(QString("%1%").arg(value));
    updateMuteButton();

    if (!m_muted) {
        emit volumeChanged(value);
    }

    if (value > 0 && m_muted) {
        m_muted = false;
        emit mutedChanged(false);
    }
}

void VolumeSlider::updateMuteButton() {
    int vol = m_slider->value();
    QString text;

    // Simple speaker icon representation
    if (m_muted || vol == 0) {
        text = "🔇";
    } else {
        text = "🔊";
    }

    m_muteButton->setText(text);
}
