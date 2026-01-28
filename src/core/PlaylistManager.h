#ifndef PLAYLISTMANAGER_H
#define PLAYLISTMANAGER_H

#include <QObject>
#include <QVector>
#include <QString>

class Playlist;

class PlaylistManager : public QObject {
    Q_OBJECT

public:
    explicit PlaylistManager(QObject* parent = nullptr);
    ~PlaylistManager();

    // Playlist management
    Playlist* createPlaylist(const QString& name);
    void addPlaylist(Playlist* playlist);
    void removePlaylist(int index);
    void removePlaylist(Playlist* playlist);

    // Access
    Playlist* playlist(int index) const;
    Playlist* playlistByName(const QString& name) const;
    Playlist* currentPlaylist() const;
    int currentPlaylistIndex() const;
    int count() const;
    bool isEmpty() const;

    // Navigation
    void setCurrentPlaylist(int index);
    void setCurrentPlaylist(Playlist* playlist);

    // Persistence
    bool saveToDirectory(const QString& dirPath) const;
    bool loadFromDirectory(const QString& dirPath);

    // Get all playlists
    QVector<Playlist*> playlists() const;

signals:
    void playlistAdded(int index);
    void playlistRemoved(int index);
    void currentPlaylistChanged(Playlist* playlist);

private:
    QVector<Playlist*> m_playlists;
    int m_currentIndex;
};

#endif // PLAYLISTMANAGER_H
