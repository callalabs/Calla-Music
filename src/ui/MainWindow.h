#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QPoint>
#include <QWidget>
#include <QStackedWidget>
#include "core/AudioEngine.h"

class PlaylistManager;
class Playlist;
class Track;
class TrackInfoWidget;
class ControlBar;
class PlaylistWidget;
class VolumeSlider;
class SideBar;
class TabBar;
class VisualizationsWidget;
class QPushButton;
class QFrame;
class QLabel;
class QVBoxLayout;
class QMovie;

class GrainOverlay : public QWidget {
    Q_OBJECT
public:
    explicit GrainOverlay(QWidget* parent = nullptr);
protected:
    void paintEvent(QPaintEvent* event) override;
private:
    QImage m_noiseTexture;
    void generateNoiseTexture();
};

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = nullptr);
    ~MainWindow();

protected:
    void closeEvent(QCloseEvent* event) override;
    void dragEnterEvent(QDragEnterEvent* event) override;
    void dropEvent(QDropEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;
    void mouseReleaseEvent(QMouseEvent* event) override;
    void keyPressEvent(QKeyEvent* event) override;
    void resizeEvent(QResizeEvent* event) override;

private slots:
    // Playback control
    void onPlayPause();
    void onStop();
    void onPrevious();
    void onNext();
    void onSeek(double position);

    // Playlist
    void onTrackDoubleClicked(int index);
    void onAddFiles();
    void onAddFolder();
    void onRemoveTrack(int index);
    void onClearPlaylist();
    void onNewPlaylist();
    void onSavePlaylist();
    void onLoadPlaylist();
    void onPlaylistSelected(int index);

    // Audio engine signals
    void onStateChanged(PlaybackState state);
    void onPositionChanged(double position);
    void onTrackFinished();
    void onVolumeChanged(int volume);
    void onAudioError(const QString& error);

    // Shuffle and repeat
    void onShuffleClicked();
    void onRepeatClicked();

    // Sidebar navigation
    void onSidebarButtonClicked(int index);

    // Tab navigation
    void onTabChanged(int index);

    // Visualizations/Customization
    void onAccentColorChanged(const QColor& color);
    void onGrainIntensityChanged(int intensity);
    void onGrainEnabledChanged(bool enabled);
    void onVisualizationsReset();

private:
    void setupUi();
    void setupMenuBar();
    void setupConnections();
    void loadSettings();
    void saveSettings();

    void playTrack(int index);
    void playCurrentTrack();
    void addFilesToPlaylist(const QStringList& files);
    void addFolderToPlaylist(const QString& folderPath);

    // Core components
    AudioEngine* m_audioEngine;
    PlaylistManager* m_playlistManager;

    // UI components
    SideBar* m_sidebar;
    TabBar* m_tabBar;
    TrackInfoWidget* m_trackInfo;
    ControlBar* m_controlBar;
    PlaylistWidget* m_playlistWidget;
    VolumeSlider* m_volumeSlider;
    GrainOverlay* m_grainOverlay;

    // Main content frame
    QFrame* m_contentFrame;
    QWidget* m_playerContent;

    // Stacked widget for switching between player and fullscreen playlist
    QStackedWidget* m_contentStack;
    QWidget* m_playerView;
    QWidget* m_fullscreenPlaylistView;
    PlaylistWidget* m_fullscreenPlaylist;
    bool m_showingFullscreenPlaylist;

    // Alien GIF view
    QWidget* m_alienView;
    QLabel* m_alienLabel;
    QMovie* m_alienMovie;

    // Visualizations/Customization view
    QWidget* m_visualizationsView;
    VisualizationsWidget* m_visualizationsWidget;

    // For frameless window dragging
    QPoint m_dragPosition;
    bool m_dragging;
    QPushButton* m_closeButton;
};

#endif // MAINWINDOW_H
