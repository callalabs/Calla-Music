#include "Track.h"
#include <QRegularExpression>
#include <SDL2/SDL.h>
#include <SDL2/SDL_mixer.h>

Track::Track()
    : m_year(0)
    , m_trackNumber(0)
    , m_duration(0.0)
{
}

Track::Track(const QString& filePath)
    : m_filePath(filePath)
    , m_year(0)
    , m_trackNumber(0)
    , m_duration(0.0)
{
    extractMetadataFromFileName();
    readDurationFromFile();
}

QString Track::filePath() const {
    return m_filePath;
}

QString Track::fileName() const {
    return QFileInfo(m_filePath).fileName();
}

QString Track::directory() const {
    return QFileInfo(m_filePath).absolutePath();
}

bool Track::exists() const {
    return QFileInfo::exists(m_filePath);
}

bool Track::isValid() const {
    if (m_filePath.isEmpty()) {
        return false;
    }

    QFileInfo info(m_filePath);
    if (!info.exists() || !info.isFile()) {
        return false;
    }

    // Check for supported extensions
    QString suffix = info.suffix().toLower();
    static const QStringList supportedFormats = {
        "mp3", "wav", "ogg", "flac", "m4a", "aac", "wma"
    };

    return supportedFormats.contains(suffix);
}

QString Track::title() const {
    return m_title;
}

QString Track::artist() const {
    return m_artist;
}

QString Track::album() const {
    return m_album;
}

QString Track::genre() const {
    return m_genre;
}

int Track::year() const {
    return m_year;
}

int Track::trackNumber() const {
    return m_trackNumber;
}

double Track::duration() const {
    return m_duration;
}

void Track::setTitle(const QString& title) {
    m_title = title;
}

void Track::setArtist(const QString& artist) {
    m_artist = artist;
}

void Track::setAlbum(const QString& album) {
    m_album = album;
}

void Track::setGenre(const QString& genre) {
    m_genre = genre;
}

void Track::setYear(int year) {
    m_year = year;
}

void Track::setTrackNumber(int number) {
    m_trackNumber = number;
}

void Track::setDuration(double duration) {
    m_duration = duration;
}

QString Track::displayName() const {
    if (!m_artist.isEmpty() && !m_title.isEmpty()) {
        return QString("%1 - %2").arg(m_artist, m_title);
    }
    if (!m_title.isEmpty()) {
        return m_title;
    }
    return QFileInfo(m_filePath).completeBaseName();
}

QString Track::durationString() const {
    if (m_duration <= 0) {
        return "--:--";
    }

    int totalSeconds = static_cast<int>(m_duration);
    int hours = totalSeconds / 3600;
    int minutes = (totalSeconds % 3600) / 60;
    int seconds = totalSeconds % 60;

    if (hours > 0) {
        return QString("%1:%2:%3")
            .arg(hours)
            .arg(minutes, 2, 10, QChar('0'))
            .arg(seconds, 2, 10, QChar('0'));
    }

    return QString("%1:%2")
        .arg(minutes)
        .arg(seconds, 2, 10, QChar('0'));
}

QJsonObject Track::toJson() const {
    QJsonObject obj;
    obj["filePath"] = m_filePath;
    obj["title"] = m_title;
    obj["artist"] = m_artist;
    obj["album"] = m_album;
    obj["genre"] = m_genre;
    obj["year"] = m_year;
    obj["trackNumber"] = m_trackNumber;
    obj["duration"] = m_duration;
    return obj;
}

Track Track::fromJson(const QJsonObject& json) {
    Track track;
    track.m_filePath = json["filePath"].toString();
    track.m_title = json["title"].toString();
    track.m_artist = json["artist"].toString();
    track.m_album = json["album"].toString();
    track.m_genre = json["genre"].toString();
    track.m_year = json["year"].toInt();
    track.m_trackNumber = json["trackNumber"].toInt();
    track.m_duration = json["duration"].toDouble();

    // If metadata is empty, try to extract from filename
    if (track.m_title.isEmpty()) {
        track.extractMetadataFromFileName();
    }

    return track;
}

bool Track::operator==(const Track& other) const {
    return m_filePath == other.m_filePath;
}

bool Track::operator!=(const Track& other) const {
    return !(*this == other);
}

void Track::extractMetadataFromFileName() {
    QString baseName = QFileInfo(m_filePath).completeBaseName();

    // Try to parse "Artist - Title" format
    static QRegularExpression artistTitlePattern(R"(^(.+?)\s*-\s*(.+)$)");
    QRegularExpressionMatch match = artistTitlePattern.match(baseName);

    if (match.hasMatch()) {
        m_artist = match.captured(1).trimmed();
        m_title = match.captured(2).trimmed();
    } else {
        m_title = baseName;
    }

    // Try to extract track number from beginning
    static QRegularExpression trackNumberPattern(R"(^(\d+)[\.\-\s]+(.+)$)");
    match = trackNumberPattern.match(m_title);

    if (match.hasMatch()) {
        m_trackNumber = match.captured(1).toInt();
        m_title = match.captured(2).trimmed();
    }
}

void Track::readDurationFromFile() {
    if (m_filePath.isEmpty() || m_duration > 0) {
        return;
    }

    // Try to load the file to get duration
    Mix_Music* music = Mix_LoadMUS(m_filePath.toUtf8().constData());
    if (music) {
        m_duration = Mix_MusicDuration(music);
        if (m_duration < 0) {
            m_duration = 0;
        }
        Mix_FreeMusic(music);
    }
}
