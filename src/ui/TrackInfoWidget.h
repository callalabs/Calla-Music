#ifndef TRACKINFOWIDGET_H
#define TRACKINFOWIDGET_H

#include <QWidget>
#include <QLabel>
#include <QSlider>
#include "core/Track.h"

class TrackInfoWidget : public QWidget {
    Q_OBJECT

public:
    explicit TrackInfoWidget(QWidget* parent = nullptr);

    void setTrack(const Track& track);
    void clearTrack();

    void setPosition(double position); // 0.0 to 1.0
    void setDuration(double duration); // in seconds

signals:
    void seekRequested(double position);

private slots:
    void onSliderPressed();
    void onSliderReleased();
    void onSliderMoved(int value);

private:
    QString formatTime(double seconds) const;

    QLabel* m_titleLabel;
    QLabel* m_artistLabel;
    QLabel* m_albumLabel;
    QSlider* m_progressSlider;
    QLabel* m_currentTimeLabel;
    QLabel* m_totalTimeLabel;

    double m_duration;
    bool m_seeking;
};

#endif // TRACKINFOWIDGET_H
