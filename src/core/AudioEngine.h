#ifndef AUDIOENGINE_H
#define AUDIOENGINE_H

#include <QObject>
#include <QString>
#include <QTimer>
#include <SDL2/SDL.h>
#include <SDL2/SDL_mixer.h>
#include <memory>

class Track;

enum class PlaybackState {
    Stopped,
    Playing,
    Paused
};

enum class RepeatMode {
    None,
    One,
    All
};

class AudioEngine : public QObject {
    Q_OBJECT

public:
    explicit AudioEngine(QObject* parent = nullptr);
    ~AudioEngine();

    bool initialize();
    void shutdown();

    // Playback control
    bool loadTrack(const QString& filePath);
    void play();
    void pause();
    void stop();
    void togglePlayPause();

    // Volume control (0-100)
    void setVolume(int volume);
    int volume() const;

    // Position control
    void seek(double position); // 0.0 to 1.0
    double position() const;
    double duration() const;

    // State
    PlaybackState state() const;
    bool isPlaying() const;
    bool isPaused() const;
    bool isStopped() const;

    // Current track info
    QString currentTrackPath() const;

signals:
    void stateChanged(PlaybackState state);
    void positionChanged(double position);
    void trackFinished();
    void volumeChanged(int volume);
    void errorOccurred(const QString& error);

public slots:
    void updatePosition();

private:
    static void onMusicFinished();
    static AudioEngine* s_instance;

    bool m_initialized;
    Mix_Music* m_music;
    PlaybackState m_state;
    int m_volume;
    QString m_currentTrackPath;
    double m_trackDuration;

    QTimer* m_positionTimer;
};

#endif // AUDIOENGINE_H
