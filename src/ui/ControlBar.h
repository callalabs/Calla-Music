#ifndef CONTROLBAR_H
#define CONTROLBAR_H

#include <QWidget>
#include <QPushButton>
#include "core/AudioEngine.h"

class ControlBar : public QWidget {
    Q_OBJECT

public:
    explicit ControlBar(QWidget* parent = nullptr);

    void setPlaybackState(PlaybackState state);
    void setShuffleEnabled(bool enabled);
    void setRepeatMode(RepeatMode mode);

signals:
    void playPauseClicked();
    void stopClicked();
    void previousClicked();
    void nextClicked();
    void shuffleClicked();
    void repeatClicked();

private:
    void updatePlayPauseButton();
    void updateShuffleButton();
    void updateRepeatButton();
    void updateNavigationButtons();

    QPushButton* m_shuffleButton;
    QPushButton* m_prevButton;
    QPushButton* m_playPauseButton;
    QPushButton* m_stopButton;
    QPushButton* m_nextButton;
    QPushButton* m_repeatButton;

    PlaybackState m_state;
    bool m_shuffleEnabled;
    RepeatMode m_repeatMode;
};

#endif // CONTROLBAR_H
