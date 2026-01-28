#include "PlaylistManager.h"
#include "Playlist.h"
#include <QDir>
#include <QFileInfo>

PlaylistManager::PlaylistManager(QObject* parent)
    : QObject(parent)
    , m_currentIndex(-1)
{
}

PlaylistManager::~PlaylistManager() {
    qDeleteAll(m_playlists);
}

Playlist* PlaylistManager::createPlaylist(const QString& name) {
    Playlist* playlist = new Playlist(name, this);
    addPlaylist(playlist);
    return playlist;
}

void PlaylistManager::addPlaylist(Playlist* playlist) {
    if (!playlist || m_playlists.contains(playlist)) {
        return;
    }

    playlist->setParent(this);
    m_playlists.append(playlist);
    emit playlistAdded(m_playlists.size() - 1);

    // Auto-select first playlist
    if (m_currentIndex < 0) {
        setCurrentPlaylist(0);
    }
}

void PlaylistManager::removePlaylist(int index) {
    if (index < 0 || index >= m_playlists.size()) {
        return;
    }

    Playlist* playlist = m_playlists.takeAt(index);
    delete playlist;

    // Adjust current index
    if (m_currentIndex == index) {
        if (m_currentIndex >= m_playlists.size()) {
            m_currentIndex = m_playlists.size() - 1;
        }
        emit currentPlaylistChanged(currentPlaylist());
    } else if (m_currentIndex > index) {
        m_currentIndex--;
    }

    emit playlistRemoved(index);
}

void PlaylistManager::removePlaylist(Playlist* playlist) {
    int index = m_playlists.indexOf(playlist);
    if (index >= 0) {
        removePlaylist(index);
    }
}

Playlist* PlaylistManager::playlist(int index) const {
    if (index < 0 || index >= m_playlists.size()) {
        return nullptr;
    }
    return m_playlists.at(index);
}

Playlist* PlaylistManager::playlistByName(const QString& name) const {
    for (Playlist* p : m_playlists) {
        if (p->name() == name) {
            return p;
        }
    }
    return nullptr;
}

Playlist* PlaylistManager::currentPlaylist() const {
    return playlist(m_currentIndex);
}

int PlaylistManager::currentPlaylistIndex() const {
    return m_currentIndex;
}

int PlaylistManager::count() const {
    return m_playlists.size();
}

bool PlaylistManager::isEmpty() const {
    return m_playlists.isEmpty();
}

void PlaylistManager::setCurrentPlaylist(int index) {
    if (index < -1 || index >= m_playlists.size() || index == m_currentIndex) {
        return;
    }

    m_currentIndex = index;
    emit currentPlaylistChanged(currentPlaylist());
}

void PlaylistManager::setCurrentPlaylist(Playlist* playlist) {
    int index = m_playlists.indexOf(playlist);
    setCurrentPlaylist(index);
}

bool PlaylistManager::saveToDirectory(const QString& dirPath) const {
    QDir dir(dirPath);
    if (!dir.exists()) {
        dir.mkpath(".");
    }

    bool success = true;
    for (int i = 0; i < m_playlists.size(); ++i) {
        Playlist* p = m_playlists.at(i);
        QString fileName = QString("%1.json").arg(p->name());
        // Sanitize filename
        fileName.replace(QRegularExpression(R"([<>:"/\\|?*])"), "_");
        QString filePath = dir.filePath(fileName);

        if (!p->saveToFile(filePath)) {
            success = false;
        }
    }

    return success;
}

bool PlaylistManager::loadFromDirectory(const QString& dirPath) {
    QDir dir(dirPath);
    if (!dir.exists()) {
        return false;
    }

    QStringList filters;
    filters << "*.json";
    QFileInfoList files = dir.entryInfoList(filters, QDir::Files);

    for (const QFileInfo& fileInfo : files) {
        Playlist* playlist = Playlist::loadFromFile(fileInfo.absoluteFilePath(), this);
        if (playlist) {
            m_playlists.append(playlist);
            emit playlistAdded(m_playlists.size() - 1);
        }
    }

    if (!m_playlists.isEmpty() && m_currentIndex < 0) {
        setCurrentPlaylist(0);
    }

    return !m_playlists.isEmpty();
}

QVector<Playlist*> PlaylistManager::playlists() const {
    return m_playlists;
}
