#ifndef TRACK_H
#define TRACK_H

#include <QString>
#include <QFileInfo>
#include <QJsonObject>

class Track {
public:
    Track();
    explicit Track(const QString& filePath);

    // File info
    QString filePath() const;
    QString fileName() const;
    QString directory() const;
    bool exists() const;
    bool isValid() const;

    // Metadata
    QString title() const;
    QString artist() const;
    QString album() const;
    QString genre() const;
    int year() const;
    int trackNumber() const;
    double duration() const; // in seconds

    // Setters for metadata
    void setTitle(const QString& title);
    void setArtist(const QString& artist);
    void setAlbum(const QString& album);
    void setGenre(const QString& genre);
    void setYear(int year);
    void setTrackNumber(int number);
    void setDuration(double duration);

    // Display
    QString displayName() const;
    QString durationString() const;

    // Serialization
    QJsonObject toJson() const;
    static Track fromJson(const QJsonObject& json);

    // Comparison
    bool operator==(const Track& other) const;
    bool operator!=(const Track& other) const;

private:
    void extractMetadataFromFileName();
    void readDurationFromFile();

    QString m_filePath;
    QString m_title;
    QString m_artist;
    QString m_album;
    QString m_genre;
    int m_year;
    int m_trackNumber;
    double m_duration;
};

#endif // TRACK_H
