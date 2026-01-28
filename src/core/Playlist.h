#ifndef PLAYLIST_H
#define PLAYLIST_H

#include "Track.h"
#include "AudioEngine.h"
#include <QObject>
#include <QVector>
#include <QString>
#include <QJsonObject>
#include <random>

class Playlist : public QObject {
    Q_OBJECT

public:
    explicit Playlist(QObject* parent = nullptr);
    explicit Playlist(const QString& name, QObject* parent = nullptr);

    // Playlist info
    QString name() const;
    void setName(const QString& name);

    // Track management
    void addTrack(const Track& track);
    void addTracks(const QVector<Track>& tracks);
    void insertTrack(int index, const Track& track);
    void removeTrack(int index);
    void removeTrack(const Track& track);
    void moveTrack(int fromIndex, int toIndex);
    void clear();

    // Track access
    Track track(int index) const;
    Track currentTrack() const;
    int currentIndex() const;
    int count() const;
    bool isEmpty() const;
    bool contains(const Track& track) const;
    int indexOf(const Track& track) const;

    // Navigation
    void setCurrentIndex(int index);
    bool hasNext() const;
    bool hasPrevious() const;
    Track next();
    Track previous();

    // Shuffle
    void setShuffle(bool enabled);
    bool shuffleEnabled() const;
    void reshuffleQueue();

    // Repeat
    void setRepeatMode(RepeatMode mode);
    RepeatMode repeatMode() const;

    // Search
    QVector<int> search(const QString& query) const;

    // Serialization
    QJsonObject toJson() const;
    static Playlist* fromJson(const QJsonObject& json, QObject* parent = nullptr);

    // File operations
    bool saveToFile(const QString& filePath) const;
    static Playlist* loadFromFile(const QString& filePath, QObject* parent = nullptr);

    // Get all tracks
    QVector<Track> tracks() const;

signals:
    void trackAdded(int index);
    void trackRemoved(int index);
    void trackMoved(int fromIndex, int toIndex);
    void currentIndexChanged(int index);
    void playlistCleared();
    void shuffleChanged(bool enabled);
    void repeatModeChanged(RepeatMode mode);

private:
    void generateShuffleQueue();
    int shuffleIndexToActual(int shuffleIndex) const;

    QString m_name;
    QVector<Track> m_tracks;
    int m_currentIndex;
    bool m_shuffleEnabled;
    RepeatMode m_repeatMode;

    // Shuffle queue - indices into m_tracks
    QVector<int> m_shuffleQueue;
    int m_shufflePosition;
    std::mt19937 m_rng;
};

#endif // PLAYLIST_H
