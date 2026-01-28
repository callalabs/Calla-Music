#ifndef VOLUMESLIDER_H
#define VOLUMESLIDER_H

#include <QWidget>
#include <QSlider>
#include <QPushButton>
#include <QLabel>

class VolumeSlider : public QWidget {
    Q_OBJECT

public:
    explicit VolumeSlider(QWidget* parent = nullptr);

    int volume() const;
    bool isMuted() const;

public slots:
    void setVolume(int volume);
    void setMuted(bool muted);
    void toggleMute();

signals:
    void volumeChanged(int volume);
    void mutedChanged(bool muted);

private slots:
    void onSliderValueChanged(int value);
    void updateMuteButton();

private:
    QSlider* m_slider;
    QPushButton* m_muteButton;
    QLabel* m_volumeLabel;

    int m_previousVolume;
    bool m_muted;
};

#endif // VOLUMESLIDER_H
