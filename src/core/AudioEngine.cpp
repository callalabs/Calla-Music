#include "AudioEngine.h"
#include <QTimer>
#include <QDebug>

AudioEngine* AudioEngine::s_instance = nullptr;

AudioEngine::AudioEngine(QObject* parent)
    : QObject(parent)
    , m_initialized(false)
    , m_music(nullptr)
    , m_state(PlaybackState::Stopped)
    , m_volume(75)
    , m_trackDuration(0.0)
    , m_positionTimer(nullptr)
{
    s_instance = this;
}

AudioEngine::~AudioEngine() {
    shutdown();
    s_instance = nullptr;
}

bool AudioEngine::initialize() {
    if (m_initialized) {
        return true;
    }

    // Initialize SDL
    if (SDL_Init(SDL_INIT_AUDIO) < 0) {
        emit errorOccurred(QString("SDL initialization failed: %1").arg(SDL_GetError()));
        return false;
    }

    // Initialize SDL_mixer
    int flags = MIX_INIT_MP3 | MIX_INIT_OGG | MIX_INIT_FLAC;
    int initialized = Mix_Init(flags);
    if ((initialized & flags) != flags) {
        qWarning() << "Some audio formats may not be supported:" << Mix_GetError();
    }

    // Open audio device
    if (Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, 2, 2048) < 0) {
        emit errorOccurred(QString("Could not open audio device: %1").arg(Mix_GetError()));
        SDL_Quit();
        return false;
    }

    // Set up music finished callback
    Mix_HookMusicFinished(onMusicFinished);

    // Set initial volume
    Mix_VolumeMusic(static_cast<int>(m_volume * 1.28)); // Convert 0-100 to 0-128

    // Create position update timer
    m_positionTimer = new QTimer(this);
    connect(m_positionTimer, &QTimer::timeout, this, &AudioEngine::updatePosition);

    m_initialized = true;
    return true;
}

void AudioEngine::shutdown() {
    if (!m_initialized) {
        return;
    }

    stop();

    if (m_music) {
        Mix_FreeMusic(m_music);
        m_music = nullptr;
    }

    Mix_CloseAudio();
    Mix_Quit();
    SDL_Quit();

    m_initialized = false;
}

bool AudioEngine::loadTrack(const QString& filePath) {
    if (!m_initialized) {
        emit errorOccurred("Audio engine not initialized");
        return false;
    }

    // Stop current playback
    stop();

    // Free previous music
    if (m_music) {
        Mix_FreeMusic(m_music);
        m_music = nullptr;
    }

    // Load new music file
    m_music = Mix_LoadMUS(filePath.toUtf8().constData());
    if (!m_music) {
        emit errorOccurred(QString("Could not load track: %1").arg(Mix_GetError()));
        return false;
    }

    m_currentTrackPath = filePath;

    // Get duration (only works for some formats)
    m_trackDuration = Mix_MusicDuration(m_music);
    if (m_trackDuration < 0) {
        m_trackDuration = 0;
    }

    return true;
}

void AudioEngine::play() {
    if (!m_music) {
        return;
    }

    if (m_state == PlaybackState::Paused) {
        Mix_ResumeMusic();
    } else {
        if (Mix_PlayMusic(m_music, 0) < 0) {
            emit errorOccurred(QString("Could not play music: %1").arg(Mix_GetError()));
            return;
        }
    }

    m_state = PlaybackState::Playing;
    m_positionTimer->start(100); // Update position every 100ms
    emit stateChanged(m_state);
}

void AudioEngine::pause() {
    if (m_state != PlaybackState::Playing) {
        return;
    }

    Mix_PauseMusic();
    m_state = PlaybackState::Paused;
    m_positionTimer->stop();
    emit stateChanged(m_state);
}

void AudioEngine::stop() {
    if (m_state == PlaybackState::Stopped) {
        return;
    }

    Mix_HaltMusic();
    m_state = PlaybackState::Stopped;
    m_positionTimer->stop();
    emit stateChanged(m_state);
    emit positionChanged(0.0);
}

void AudioEngine::togglePlayPause() {
    if (m_state == PlaybackState::Playing) {
        pause();
    } else {
        play();
    }
}

void AudioEngine::setVolume(int volume) {
    m_volume = qBound(0, volume, 100);
    Mix_VolumeMusic(static_cast<int>(m_volume * 1.28)); // Convert 0-100 to 0-128
    emit volumeChanged(m_volume);
}

int AudioEngine::volume() const {
    return m_volume;
}

void AudioEngine::seek(double position) {
    if (!m_music || m_trackDuration <= 0) {
        return;
    }

    double targetTime = position * m_trackDuration;

    // Mix_SetMusicPosition behavior varies by format
    // For MP3, it seeks from current position; for others, from start
    Mix_RewindMusic();
    if (Mix_SetMusicPosition(targetTime) < 0) {
        qWarning() << "Seek failed:" << Mix_GetError();
    }
}

double AudioEngine::position() const {
    if (!m_music || m_trackDuration <= 0) {
        return 0.0;
    }

    double pos = Mix_GetMusicPosition(m_music);
    if (pos < 0) {
        return 0.0;
    }

    return pos / m_trackDuration;
}

double AudioEngine::duration() const {
    return m_trackDuration;
}

PlaybackState AudioEngine::state() const {
    return m_state;
}

bool AudioEngine::isPlaying() const {
    return m_state == PlaybackState::Playing;
}

bool AudioEngine::isPaused() const {
    return m_state == PlaybackState::Paused;
}

bool AudioEngine::isStopped() const {
    return m_state == PlaybackState::Stopped;
}

QString AudioEngine::currentTrackPath() const {
    return m_currentTrackPath;
}

void AudioEngine::updatePosition() {
    if (m_state == PlaybackState::Playing) {
        emit positionChanged(position());
    }
}

void AudioEngine::onMusicFinished() {
    if (s_instance) {
        s_instance->m_state = PlaybackState::Stopped;
        s_instance->m_positionTimer->stop();
        emit s_instance->stateChanged(PlaybackState::Stopped);
        emit s_instance->trackFinished();
    }
}
