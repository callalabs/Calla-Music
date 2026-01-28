#ifndef PLAYLISTWIDGET_H
#define PLAYLISTWIDGET_H

#include <QWidget>
#include <QListWidget>
#include <QLineEdit>
#include <QPushButton>
#include <QComboBox>

class Playlist;
class PlaylistManager;

class PlaylistWidget : public QWidget {
    Q_OBJECT

public:
    explicit PlaylistWidget(QWidget* parent = nullptr);

    void setPlaylistManager(PlaylistManager* manager);
    void setCurrentPlaylist(Playlist* playlist);

    void highlightTrack(int index);
    void clearHighlight();

signals:
    void trackDoubleClicked(int index);
    void addFilesRequested();
    void addFolderRequested();
    void removeTrackRequested(int index);
    void clearPlaylistRequested();
    void newPlaylistRequested();
    void savePlaylistRequested();
    void loadPlaylistRequested();
    void playlistSelected(int index);

private slots:
    void onSearchTextChanged(const QString& text);
    void onItemDoubleClicked(QListWidgetItem* item);
    void onContextMenu(const QPoint& pos);
    void refreshList();
    void onPlaylistComboChanged(int index);

private:
    void updatePlaylistCombo();

    QComboBox* m_playlistCombo;
    QPushButton* m_newPlaylistButton;
    QLineEdit* m_searchEdit;
    QListWidget* m_listWidget;
    QPushButton* m_addButton;
    QPushButton* m_removeButton;

    PlaylistManager* m_playlistManager;
    Playlist* m_currentPlaylist;
    QVector<int> m_filteredIndices; // Maps list indices to playlist indices
};

#endif // PLAYLISTWIDGET_H
