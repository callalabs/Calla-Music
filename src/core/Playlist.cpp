#include "Playlist.h"
#include "AudioEngine.h"
#include <QJsonArray>
#include <QJsonDocument>
#include <QFile>
#include <algorithm>
#include <chrono>

Playlist::Playlist(QObject* parent)
    : QObject(parent)
    , m_name("Untitled Playlist")
    , m_currentIndex(-1)
    , m_shuffleEnabled(false)
    , m_repeatMode(RepeatMode::None)
    , m_shufflePosition(-1)
    , m_rng(std::chrono::steady_clock::now().time_since_epoch().count())
{
}

Playlist::Playlist(const QString& name, QObject* parent)
    : QObject(parent)
    , m_name(name)
    , m_currentIndex(-1)
    , m_shuffleEnabled(false)
    , m_repeatMode(RepeatMode::None)
    , m_shufflePosition(-1)
    , m_rng(std::chrono::steady_clock::now().time_since_epoch().count())
{
}

QString Playlist::name() const {
    return m_name;
}

void Playlist::setName(const QString& name) {
    m_name = name;
}

void Playlist::addTrack(const Track& track) {
    m_tracks.append(track);
    emit trackAdded(m_tracks.size() - 1);

    if (m_shuffleEnabled) {
        m_shuffleQueue.append(m_tracks.size() - 1);
    }
}

void Playlist::addTracks(const QVector<Track>& tracks) {
    for (const Track& track : tracks) {
        addTrack(track);
    }
}

void Playlist::insertTrack(int index, const Track& track) {
    if (index < 0 || index > m_tracks.size()) {
        return;
    }

    m_tracks.insert(index, track);

    // Adjust current index if necessary
    if (m_currentIndex >= index) {
        m_currentIndex++;
    }

    emit trackAdded(index);

    if (m_shuffleEnabled) {
        // Update shuffle queue indices
        for (int& i : m_shuffleQueue) {
            if (i >= index) {
                i++;
            }
        }
        m_shuffleQueue.append(index);
    }
}

void Playlist::removeTrack(int index) {
    if (index < 0 || index >= m_tracks.size()) {
        return;
    }

    m_tracks.removeAt(index);

    // Adjust current index
    if (m_currentIndex == index) {
        if (m_currentIndex >= m_tracks.size()) {
            m_currentIndex = m_tracks.size() - 1;
        }
        emit currentIndexChanged(m_currentIndex);
    } else if (m_currentIndex > index) {
        m_currentIndex--;
    }

    emit trackRemoved(index);

    if (m_shuffleEnabled) {
        // Remove from shuffle queue and adjust indices
        m_shuffleQueue.removeAll(index);
        for (int& i : m_shuffleQueue) {
            if (i > index) {
                i--;
            }
        }
    }
}

void Playlist::removeTrack(const Track& track) {
    int index = indexOf(track);
    if (index >= 0) {
        removeTrack(index);
    }
}

void Playlist::moveTrack(int fromIndex, int toIndex) {
    if (fromIndex < 0 || fromIndex >= m_tracks.size() ||
        toIndex < 0 || toIndex >= m_tracks.size() ||
        fromIndex == toIndex) {
        return;
    }

    Track track = m_tracks.takeAt(fromIndex);
    m_tracks.insert(toIndex, track);

    // Adjust current index
    if (m_currentIndex == fromIndex) {
        m_currentIndex = toIndex;
    } else if (fromIndex < m_currentIndex && toIndex >= m_currentIndex) {
        m_currentIndex--;
    } else if (fromIndex > m_currentIndex && toIndex <= m_currentIndex) {
        m_currentIndex++;
    }

    emit trackMoved(fromIndex, toIndex);
}

void Playlist::clear() {
    m_tracks.clear();
    m_currentIndex = -1;
    m_shuffleQueue.clear();
    m_shufflePosition = -1;
    emit playlistCleared();
}

Track Playlist::track(int index) const {
    if (index < 0 || index >= m_tracks.size()) {
        return Track();
    }
    return m_tracks.at(index);
}

Track Playlist::currentTrack() const {
    return track(m_currentIndex);
}

int Playlist::currentIndex() const {
    return m_currentIndex;
}

int Playlist::count() const {
    return m_tracks.size();
}

bool Playlist::isEmpty() const {
    return m_tracks.isEmpty();
}

bool Playlist::contains(const Track& track) const {
    return m_tracks.contains(track);
}

int Playlist::indexOf(const Track& track) const {
    return m_tracks.indexOf(track);
}

void Playlist::setCurrentIndex(int index) {
    if (index < -1 || index >= m_tracks.size()) {
        return;
    }

    m_currentIndex = index;

    // Update shuffle position
    if (m_shuffleEnabled && index >= 0) {
        m_shufflePosition = m_shuffleQueue.indexOf(index);
    }

    emit currentIndexChanged(m_currentIndex);
}

bool Playlist::hasNext() const {
    if (isEmpty()) {
        return false;
    }

    if (m_repeatMode == RepeatMode::One || m_repeatMode == RepeatMode::All) {
        return true;
    }

    if (m_shuffleEnabled) {
        return m_shufflePosition < m_shuffleQueue.size() - 1;
    }

    return m_currentIndex < m_tracks.size() - 1;
}

bool Playlist::hasPrevious() const {
    if (isEmpty()) {
        return false;
    }

    if (m_repeatMode == RepeatMode::One || m_repeatMode == RepeatMode::All) {
        return true;
    }

    if (m_shuffleEnabled) {
        return m_shufflePosition > 0;
    }

    return m_currentIndex > 0;
}

Track Playlist::next() {
    if (isEmpty()) {
        return Track();
    }

    if (m_repeatMode == RepeatMode::One) {
        // Stay on current track
        return currentTrack();
    }

    int nextIndex;

    if (m_shuffleEnabled) {
        m_shufflePosition++;
        if (m_shufflePosition >= m_shuffleQueue.size()) {
            if (m_repeatMode == RepeatMode::All) {
                reshuffleQueue();
                m_shufflePosition = 0;
            } else {
                m_shufflePosition = m_shuffleQueue.size() - 1;
                return Track();
            }
        }
        nextIndex = m_shuffleQueue.at(m_shufflePosition);
    } else {
        nextIndex = m_currentIndex + 1;
        if (nextIndex >= m_tracks.size()) {
            if (m_repeatMode == RepeatMode::All) {
                nextIndex = 0;
            } else {
                return Track();
            }
        }
    }

    m_currentIndex = nextIndex;
    emit currentIndexChanged(m_currentIndex);
    return currentTrack();
}

Track Playlist::previous() {
    if (isEmpty()) {
        return Track();
    }

    if (m_repeatMode == RepeatMode::One) {
        return currentTrack();
    }

    int prevIndex;

    if (m_shuffleEnabled) {
        m_shufflePosition--;
        if (m_shufflePosition < 0) {
            if (m_repeatMode == RepeatMode::All) {
                m_shufflePosition = m_shuffleQueue.size() - 1;
            } else {
                m_shufflePosition = 0;
                return Track();
            }
        }
        prevIndex = m_shuffleQueue.at(m_shufflePosition);
    } else {
        prevIndex = m_currentIndex - 1;
        if (prevIndex < 0) {
            if (m_repeatMode == RepeatMode::All) {
                prevIndex = m_tracks.size() - 1;
            } else {
                return Track();
            }
        }
    }

    m_currentIndex = prevIndex;
    emit currentIndexChanged(m_currentIndex);
    return currentTrack();
}

void Playlist::setShuffle(bool enabled) {
    if (m_shuffleEnabled == enabled) {
        return;
    }

    m_shuffleEnabled = enabled;

    if (enabled) {
        generateShuffleQueue();
    }

    emit shuffleChanged(enabled);
}

bool Playlist::shuffleEnabled() const {
    return m_shuffleEnabled;
}

void Playlist::reshuffleQueue() {
    generateShuffleQueue();
}

void Playlist::setRepeatMode(RepeatMode mode) {
    if (m_repeatMode == mode) {
        return;
    }

    m_repeatMode = mode;
    emit repeatModeChanged(mode);
}

RepeatMode Playlist::repeatMode() const {
    return m_repeatMode;
}

QVector<int> Playlist::search(const QString& query) const {
    QVector<int> results;
    QString lowerQuery = query.toLower();

    for (int i = 0; i < m_tracks.size(); ++i) {
        const Track& t = m_tracks.at(i);
        if (t.title().toLower().contains(lowerQuery) ||
            t.artist().toLower().contains(lowerQuery) ||
            t.album().toLower().contains(lowerQuery) ||
            t.fileName().toLower().contains(lowerQuery)) {
            results.append(i);
        }
    }

    return results;
}

QJsonObject Playlist::toJson() const {
    QJsonObject obj;
    obj["name"] = m_name;

    QJsonArray tracksArray;
    for (const Track& t : m_tracks) {
        tracksArray.append(t.toJson());
    }
    obj["tracks"] = tracksArray;

    return obj;
}

Playlist* Playlist::fromJson(const QJsonObject& json, QObject* parent) {
    Playlist* playlist = new Playlist(json["name"].toString(), parent);

    QJsonArray tracksArray = json["tracks"].toArray();
    for (const QJsonValue& value : tracksArray) {
        Track track = Track::fromJson(value.toObject());
        if (track.isValid()) {
            playlist->m_tracks.append(track);
        }
    }

    return playlist;
}

bool Playlist::saveToFile(const QString& filePath) const {
    QFile file(filePath);
    if (!file.open(QIODevice::WriteOnly)) {
        return false;
    }

    QJsonDocument doc(toJson());
    file.write(doc.toJson());
    return true;
}

Playlist* Playlist::loadFromFile(const QString& filePath, QObject* parent) {
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly)) {
        return nullptr;
    }

    QJsonDocument doc = QJsonDocument::fromJson(file.readAll());
    if (doc.isNull() || !doc.isObject()) {
        return nullptr;
    }

    return fromJson(doc.object(), parent);
}

QVector<Track> Playlist::tracks() const {
    return m_tracks;
}

void Playlist::generateShuffleQueue() {
    m_shuffleQueue.clear();
    m_shuffleQueue.reserve(m_tracks.size());

    for (int i = 0; i < m_tracks.size(); ++i) {
        m_shuffleQueue.append(i);
    }

    // Fisher-Yates shuffle
    for (int i = m_shuffleQueue.size() - 1; i > 0; --i) {
        std::uniform_int_distribution<int> dist(0, i);
        int j = dist(m_rng);
        std::swap(m_shuffleQueue[i], m_shuffleQueue[j]);
    }

    // If we have a current track, move it to the front
    if (m_currentIndex >= 0) {
        int pos = m_shuffleQueue.indexOf(m_currentIndex);
        if (pos > 0) {
            std::swap(m_shuffleQueue[0], m_shuffleQueue[pos]);
        }
        m_shufflePosition = 0;
    } else {
        m_shufflePosition = -1;
    }
}

int Playlist::shuffleIndexToActual(int shuffleIndex) const {
    if (shuffleIndex < 0 || shuffleIndex >= m_shuffleQueue.size()) {
        return -1;
    }
    return m_shuffleQueue.at(shuffleIndex);
}
