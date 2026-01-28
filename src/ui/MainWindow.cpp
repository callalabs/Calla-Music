#include "MainWindow.h"
#include "TrackInfoWidget.h"
#include "ControlBar.h"
#include "PlaylistWidget.h"
#include "VolumeSlider.h"
#include "SideBar.h"
#include "TabBar.h"
#include "VisualizationsWidget.h"
#include "core/Playlist.h"
#include "core/PlaylistManager.h"
#include "core/Track.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QMenuBar>
#include <QMenu>
#include <QAction>
#include <QFileDialog>
#include <QMessageBox>
#include <QSettings>
#include <QStandardPaths>
#include <QDir>
#include <QDragEnterEvent>
#include <QDropEvent>
#include <QMimeData>
#include <QInputDialog>
#include <QStatusBar>
#include <QMouseEvent>
#include <QKeyEvent>
#include <QResizeEvent>
#include <QPushButton>
#include <QFrame>
#include <QPainter>
#include <QRandomGenerator>
#include <QLabel>
#include <QStackedWidget>
#include <QMovie>

// GrainOverlay implementation for the film grain/noise effect
GrainOverlay::GrainOverlay(QWidget* parent)
    : QWidget(parent)
{
    setAttribute(Qt::WA_TransparentForMouseEvents);
    setAttribute(Qt::WA_NoSystemBackground);
    setAttribute(Qt::WA_TranslucentBackground);
    generateNoiseTexture();
}

void GrainOverlay::generateNoiseTexture() {
    // Create a larger noise texture that will be tiled
    m_noiseTexture = QImage(256, 256, QImage::Format_ARGB32);
    m_noiseTexture.fill(Qt::transparent);

    QRandomGenerator* rng = QRandomGenerator::global();
    for (int y = 0; y < 256; ++y) {
        for (int x = 0; x < 256; ++x) {
            int noise = rng->bounded(40);  // Subtle noise 0-40
            int alpha = rng->bounded(15);  // Very subtle alpha 0-15
            m_noiseTexture.setPixelColor(x, y, QColor(noise, noise, noise, alpha));
        }
    }
}

void GrainOverlay::paintEvent(QPaintEvent* event) {
    Q_UNUSED(event);
    QPainter painter(this);
    painter.setOpacity(0.15);  // Very subtle grain

    // Tile the noise texture across the widget
    for (int y = 0; y < height(); y += 256) {
        for (int x = 0; x < width(); x += 256) {
            painter.drawImage(x, y, m_noiseTexture);
        }
    }
}

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent)
    , m_audioEngine(new AudioEngine(this))
    , m_playlistManager(new PlaylistManager(this))
    , m_showingFullscreenPlaylist(false)
{
    setWindowTitle("Calla Music Player");
    setWindowFlags(Qt::FramelessWindowHint);
    setFixedSize(500, 500);  // Exact size from reference image
    setAcceptDrops(true);
    m_dragging = false;

    setupUi();
    setupMenuBar();
    setupConnections();

    // Initialize audio engine
    if (!m_audioEngine->initialize()) {
        QMessageBox::critical(this, "Error", "Failed to initialize audio engine");
    }

    // Load saved settings and playlists first
    loadSettings();

    // Create default playlist if none were loaded
    if (m_playlistManager->isEmpty()) {
        m_playlistManager->createPlaylist("Default");
    }

    m_playlistWidget->setPlaylistManager(m_playlistManager);
    m_playlistWidget->setCurrentPlaylist(m_playlistManager->currentPlaylist());

    // Also set up the fullscreen playlist widget
    m_fullscreenPlaylist->setPlaylistManager(m_playlistManager);
    m_fullscreenPlaylist->setCurrentPlaylist(m_playlistManager->currentPlaylist());

    statusBar()->showMessage("Ready", 3000);
}

MainWindow::~MainWindow() {
    saveSettings();
}

void MainWindow::setupUi() {
    // Main container widget
    QWidget* mainWidget = new QWidget(this);
    mainWidget->setStyleSheet("background-color: #1a1a1a;");

    QHBoxLayout* mainHLayout = new QHBoxLayout(mainWidget);
    mainHLayout->setContentsMargins(0, 0, 0, 0);
    mainHLayout->setSpacing(0);

    // Left sidebar
    m_sidebar = new SideBar(this);
    mainHLayout->addWidget(m_sidebar);

    // Right content area (tab bar + content)
    QWidget* rightArea = new QWidget(this);
    QVBoxLayout* rightLayout = new QVBoxLayout(rightArea);
    rightLayout->setContentsMargins(0, 0, 0, 0);
    rightLayout->setSpacing(0);

    // Tab bar at top
    m_tabBar = new TabBar(this);
    rightLayout->addWidget(m_tabBar);

    // Main content frame with border effect matching reference
    m_contentFrame = new QFrame(this);
    m_contentFrame->setStyleSheet(R"(
        QFrame {
            background-color: #1c1e20;
            border: 1px solid #0a4a6a;
            border-radius: 6px;
            margin: 5px;
        }
    )");

    QVBoxLayout* frameLayout = new QVBoxLayout(m_contentFrame);
    frameLayout->setContentsMargins(0, 0, 0, 0);
    frameLayout->setSpacing(0);

    // Create stacked widget to switch between player and fullscreen playlist
    m_contentStack = new QStackedWidget(m_contentFrame);
    m_contentStack->setStyleSheet("background: transparent;");

    // === Player View (index 0) ===
    m_playerView = new QWidget(m_contentStack);
    m_playerView->setStyleSheet("background: transparent;");
    QVBoxLayout* playerLayout = new QVBoxLayout(m_playerView);
    playerLayout->setContentsMargins(10, 10, 10, 10);
    playerLayout->setSpacing(5);

    // Track info widget (title + progress)
    m_trackInfo = new TrackInfoWidget(m_playerView);
    playerLayout->addWidget(m_trackInfo);

    // Control bar with volume on same row
    QHBoxLayout* controlLayout = new QHBoxLayout();
    controlLayout->setContentsMargins(0, 0, 0, 0);
    controlLayout->setSpacing(5);

    m_controlBar = new ControlBar(m_playerView);
    m_volumeSlider = new VolumeSlider(m_playerView);

    controlLayout->addWidget(m_controlBar, 1);
    controlLayout->addWidget(m_volumeSlider);

    playerLayout->addLayout(controlLayout);

    // Playlist widget (compact in player view)
    m_playlistWidget = new PlaylistWidget(m_playerView);
    playerLayout->addWidget(m_playlistWidget, 1);

    m_contentStack->addWidget(m_playerView);

    // === Fullscreen Playlist View (index 1) ===
    m_fullscreenPlaylistView = new QWidget(m_contentStack);
    m_fullscreenPlaylistView->setStyleSheet("background: transparent;");
    QVBoxLayout* fullscreenLayout = new QVBoxLayout(m_fullscreenPlaylistView);
    fullscreenLayout->setContentsMargins(10, 10, 10, 10);
    fullscreenLayout->setSpacing(10);

    // Title for fullscreen playlist
    QLabel* playlistTitle = new QLabel("Playlist", m_fullscreenPlaylistView);
    playlistTitle->setStyleSheet(R"(
        QLabel {
            color: #4a9eff;
            font-size: 16px;
            font-weight: bold;
            background: transparent;
            padding: 5px;
        }
    )");
    playlistTitle->setAlignment(Qt::AlignCenter);
    fullscreenLayout->addWidget(playlistTitle);

    // Fullscreen playlist widget
    m_fullscreenPlaylist = new PlaylistWidget(m_fullscreenPlaylistView);
    fullscreenLayout->addWidget(m_fullscreenPlaylist, 1);

    m_contentStack->addWidget(m_fullscreenPlaylistView);

    // === Alien GIF View (index 2) ===
    m_alienView = new QWidget(m_contentStack);
    m_alienView->setStyleSheet("background: #1c1e20;");
    QVBoxLayout* alienLayout = new QVBoxLayout(m_alienView);
    alienLayout->setContentsMargins(0, 0, 0, 0);
    alienLayout->setAlignment(Qt::AlignCenter);

    m_alienLabel = new QLabel(m_alienView);
    m_alienLabel->setAlignment(Qt::AlignCenter);
    m_alienLabel->setStyleSheet("background: transparent;");

    m_alienMovie = new QMovie(":/alien.gif", QByteArray(), this);
    m_alienMovie->setScaledSize(QSize(300, 300));
    m_alienLabel->setMovie(m_alienMovie);

    alienLayout->addWidget(m_alienLabel);
    m_contentStack->addWidget(m_alienView);

    // === Visualizations/Customization View (index 3) ===
    m_visualizationsView = new QWidget(m_contentStack);
    m_visualizationsView->setStyleSheet("background: transparent;");
    QVBoxLayout* vizLayout = new QVBoxLayout(m_visualizationsView);
    vizLayout->setContentsMargins(0, 0, 0, 0);

    m_visualizationsWidget = new VisualizationsWidget(m_visualizationsView);
    vizLayout->addWidget(m_visualizationsWidget);

    m_contentStack->addWidget(m_visualizationsView);

    // Start with player view
    m_contentStack->setCurrentIndex(0);

    frameLayout->addWidget(m_contentStack);

    // Close button in top-right corner of content frame
    m_closeButton = new QPushButton("×", m_contentFrame);
    m_closeButton->setFixedSize(20, 20);
    m_closeButton->setFlat(true);
    m_closeButton->setStyleSheet(R"(
        QPushButton {
            color: #555;
            font-size: 16px;
            font-weight: bold;
            background: transparent;
            border: none;
        }
        QPushButton:hover {
            color: #fff;
        }
    )");
    m_closeButton->setCursor(Qt::PointingHandCursor);
    connect(m_closeButton, &QPushButton::clicked, this, &QMainWindow::close);

    rightLayout->addWidget(m_contentFrame, 1);

    mainHLayout->addWidget(rightArea, 1);

    setCentralWidget(mainWidget);

    // Add grain overlay on top of everything
    m_grainOverlay = new GrainOverlay(this);
    m_grainOverlay->setGeometry(0, 0, width(), height());
    m_grainOverlay->raise();
}

void MainWindow::setupMenuBar() {
    QMenuBar* menuBar = this->menuBar();
    menuBar->setStyleSheet(R"(
        QMenuBar {
            background-color: #1a1a1a;
            color: #888;
            border: none;
            padding: 2px 5px;
        }
        QMenuBar::item {
            background: transparent;
            padding: 5px 10px;
        }
        QMenuBar::item:selected {
            background-color: #2a2c2e;
            color: #c8c8c8;
        }
    )");

    // File menu
    QMenu* fileMenu = menuBar->addMenu("&File");

    QAction* addFilesAction = fileMenu->addAction("&Add Files...");
    addFilesAction->setShortcut(QKeySequence::Open);
    connect(addFilesAction, &QAction::triggered, this, &MainWindow::onAddFiles);

    QAction* addFolderAction = fileMenu->addAction("Add &Folder...");
    connect(addFolderAction, &QAction::triggered, this, &MainWindow::onAddFolder);

    fileMenu->addSeparator();

    QAction* newPlaylistAction = fileMenu->addAction("&New Playlist");
    newPlaylistAction->setShortcut(QKeySequence::New);
    connect(newPlaylistAction, &QAction::triggered, this, &MainWindow::onNewPlaylist);

    QAction* savePlaylistAction = fileMenu->addAction("&Save Playlist...");
    savePlaylistAction->setShortcut(QKeySequence::Save);
    connect(savePlaylistAction, &QAction::triggered, this, &MainWindow::onSavePlaylist);

    QAction* loadPlaylistAction = fileMenu->addAction("&Load Playlist...");
    connect(loadPlaylistAction, &QAction::triggered, this, &MainWindow::onLoadPlaylist);

    fileMenu->addSeparator();

    QAction* exitAction = fileMenu->addAction("E&xit");
    exitAction->setShortcut(QKeySequence::Quit);
    connect(exitAction, &QAction::triggered, this, &QMainWindow::close);

    // Playback menu
    QMenu* playbackMenu = menuBar->addMenu("&Playback");

    QAction* playPauseAction = playbackMenu->addAction("&Play/Pause");
    playPauseAction->setShortcut(Qt::Key_Space);
    connect(playPauseAction, &QAction::triggered, this, &MainWindow::onPlayPause);

    QAction* stopAction = playbackMenu->addAction("&Stop");
    connect(stopAction, &QAction::triggered, this, &MainWindow::onStop);

    playbackMenu->addSeparator();

    QAction* prevAction = playbackMenu->addAction("P&revious");
    prevAction->setShortcut(QKeySequence(Qt::CTRL | Qt::Key_Left));
    connect(prevAction, &QAction::triggered, this, &MainWindow::onPrevious);

    QAction* nextAction = playbackMenu->addAction("&Next");
    nextAction->setShortcut(QKeySequence(Qt::CTRL | Qt::Key_Right));
    connect(nextAction, &QAction::triggered, this, &MainWindow::onNext);

    playbackMenu->addSeparator();

    QAction* shuffleAction = playbackMenu->addAction("Sh&uffle");
    shuffleAction->setCheckable(true);
    connect(shuffleAction, &QAction::triggered, this, &MainWindow::onShuffleClicked);

    // Help menu
    QMenu* helpMenu = menuBar->addMenu("&Help");

    QAction* aboutAction = helpMenu->addAction("&About Calla");
    connect(aboutAction, &QAction::triggered, [this]() {
        QMessageBox::about(this, "About Calla",
            "Calla Music Player\n\n"
            "A simple, elegant music player built with Qt and SDL2.\n\n"
            "Supports MP3, WAV, OGG, FLAC, and more.");
    });

    QAction* aboutQtAction = helpMenu->addAction("About &Qt");
    connect(aboutQtAction, &QAction::triggered, [this]() {
        QMessageBox::aboutQt(this, "About Qt");
    });
}

void MainWindow::setupConnections() {
    // Control bar signals
    connect(m_controlBar, &ControlBar::playPauseClicked, this, &MainWindow::onPlayPause);
    connect(m_controlBar, &ControlBar::stopClicked, this, &MainWindow::onStop);
    connect(m_controlBar, &ControlBar::previousClicked, this, &MainWindow::onPrevious);
    connect(m_controlBar, &ControlBar::nextClicked, this, &MainWindow::onNext);
    connect(m_controlBar, &ControlBar::shuffleClicked, this, &MainWindow::onShuffleClicked);
    connect(m_controlBar, &ControlBar::repeatClicked, this, &MainWindow::onRepeatClicked);

    // Track info signals
    connect(m_trackInfo, &TrackInfoWidget::seekRequested, this, &MainWindow::onSeek);

    // Volume slider signals
    connect(m_volumeSlider, &VolumeSlider::volumeChanged, m_audioEngine, &AudioEngine::setVolume);

    // Playlist widget signals
    connect(m_playlistWidget, &PlaylistWidget::trackDoubleClicked, this, &MainWindow::onTrackDoubleClicked);
    connect(m_playlistWidget, &PlaylistWidget::addFilesRequested, this, &MainWindow::onAddFiles);
    connect(m_playlistWidget, &PlaylistWidget::addFolderRequested, this, &MainWindow::onAddFolder);
    connect(m_playlistWidget, &PlaylistWidget::removeTrackRequested, this, &MainWindow::onRemoveTrack);
    connect(m_playlistWidget, &PlaylistWidget::clearPlaylistRequested, this, &MainWindow::onClearPlaylist);
    connect(m_playlistWidget, &PlaylistWidget::newPlaylistRequested, this, &MainWindow::onNewPlaylist);
    connect(m_playlistWidget, &PlaylistWidget::savePlaylistRequested, this, &MainWindow::onSavePlaylist);
    connect(m_playlistWidget, &PlaylistWidget::loadPlaylistRequested, this, &MainWindow::onLoadPlaylist);
    connect(m_playlistWidget, &PlaylistWidget::playlistSelected, this, &MainWindow::onPlaylistSelected);

    // Fullscreen playlist widget signals (same connections)
    connect(m_fullscreenPlaylist, &PlaylistWidget::trackDoubleClicked, this, &MainWindow::onTrackDoubleClicked);
    connect(m_fullscreenPlaylist, &PlaylistWidget::addFilesRequested, this, &MainWindow::onAddFiles);
    connect(m_fullscreenPlaylist, &PlaylistWidget::addFolderRequested, this, &MainWindow::onAddFolder);
    connect(m_fullscreenPlaylist, &PlaylistWidget::removeTrackRequested, this, &MainWindow::onRemoveTrack);
    connect(m_fullscreenPlaylist, &PlaylistWidget::clearPlaylistRequested, this, &MainWindow::onClearPlaylist);
    connect(m_fullscreenPlaylist, &PlaylistWidget::newPlaylistRequested, this, &MainWindow::onNewPlaylist);
    connect(m_fullscreenPlaylist, &PlaylistWidget::savePlaylistRequested, this, &MainWindow::onSavePlaylist);
    connect(m_fullscreenPlaylist, &PlaylistWidget::loadPlaylistRequested, this, &MainWindow::onLoadPlaylist);
    connect(m_fullscreenPlaylist, &PlaylistWidget::playlistSelected, this, &MainWindow::onPlaylistSelected);

    // Audio engine signals
    connect(m_audioEngine, &AudioEngine::stateChanged, this, &MainWindow::onStateChanged);
    connect(m_audioEngine, &AudioEngine::positionChanged, this, &MainWindow::onPositionChanged);
    connect(m_audioEngine, &AudioEngine::trackFinished, this, &MainWindow::onTrackFinished);
    connect(m_audioEngine, &AudioEngine::volumeChanged, this, &MainWindow::onVolumeChanged);
    connect(m_audioEngine, &AudioEngine::errorOccurred, this, &MainWindow::onAudioError);

    // Sidebar signals
    connect(m_sidebar, &SideBar::buttonClicked, this, &MainWindow::onSidebarButtonClicked);

    // Tab bar signals
    connect(m_tabBar, &TabBar::tabChanged, this, &MainWindow::onTabChanged);

    // Visualizations widget signals
    connect(m_visualizationsWidget, &VisualizationsWidget::accentColorChanged, this, &MainWindow::onAccentColorChanged);
    connect(m_visualizationsWidget, &VisualizationsWidget::grainIntensityChanged, this, &MainWindow::onGrainIntensityChanged);
    connect(m_visualizationsWidget, &VisualizationsWidget::grainEnabledChanged, this, &MainWindow::onGrainEnabledChanged);
    connect(m_visualizationsWidget, &VisualizationsWidget::resetRequested, this, &MainWindow::onVisualizationsReset);
}

void MainWindow::onSidebarButtonClicked(int index) {
    // Handle sidebar navigation
    // Index 0: Alien, 1: Music (player), 2: Playlist (fullscreen), 3: Settings, 4: User

    // Stop alien animation when switching away
    if (m_contentStack->currentIndex() == 2 && index != 0) {
        m_alienMovie->stop();
    }

    if (index == 0) {
        // Alien button - show dancing alien GIF
        m_contentStack->setCurrentIndex(2);
        m_alienMovie->start();
        m_showingFullscreenPlaylist = false;
    } else if (index == 2) {
        // Toggle fullscreen playlist view
        m_showingFullscreenPlaylist = !m_showingFullscreenPlaylist;
        if (m_showingFullscreenPlaylist) {
            m_contentStack->setCurrentIndex(1);  // Show fullscreen playlist
        } else {
            m_contentStack->setCurrentIndex(0);  // Show player view
        }
    } else if (index == 1) {
        // Music button - always show player view
        m_showingFullscreenPlaylist = false;
        m_contentStack->setCurrentIndex(0);
    }
}

void MainWindow::onTabChanged(int index) {
    // Handle tab navigation
    // Index 0: Player, 1: Playlist, 2: Visualizations, 3: Output, 4: Settings, 5: Misc

    // Stop alien animation when switching tabs
    if (m_contentStack->currentIndex() == 2) {
        m_alienMovie->stop();
    }

    if (index == 0) {
        // Player tab
        m_contentStack->setCurrentIndex(0);
        m_showingFullscreenPlaylist = false;
    } else if (index == 1) {
        // Playlist tab - show fullscreen playlist
        m_contentStack->setCurrentIndex(1);
        m_showingFullscreenPlaylist = true;
    } else if (index == 2) {
        // Visualizations tab - show customization
        m_contentStack->setCurrentIndex(3);
        m_showingFullscreenPlaylist = false;
    }
    // Other tabs can be implemented later
}

void MainWindow::onAccentColorChanged(const QColor& color) {
    Q_UNUSED(color);
    // Could apply accent color to various UI elements here
    // For now, just acknowledge the change
    statusBar()->showMessage("Accent color changed", 2000);
}

void MainWindow::onGrainIntensityChanged(int intensity) {
    if (m_grainOverlay) {
        m_grainOverlay->setVisible(intensity > 0);
        m_grainOverlay->update();
    }
    statusBar()->showMessage(QString("Grain intensity: %1%").arg(intensity), 1000);
}

void MainWindow::onGrainEnabledChanged(bool enabled) {
    if (m_grainOverlay) {
        m_grainOverlay->setVisible(enabled);
    }
    statusBar()->showMessage(enabled ? "Grain enabled" : "Grain disabled", 2000);
}

void MainWindow::onVisualizationsReset() {
    if (m_grainOverlay) {
        m_grainOverlay->setVisible(true);
    }
    statusBar()->showMessage("Settings reset to defaults", 2000);
}

void MainWindow::closeEvent(QCloseEvent* event) {
    saveSettings();
    m_audioEngine->stop();
    event->accept();
}

void MainWindow::dragEnterEvent(QDragEnterEvent* event) {
    if (event->mimeData()->hasUrls()) {
        event->acceptProposedAction();
    }
}

void MainWindow::dropEvent(QDropEvent* event) {
    QStringList files;
    for (const QUrl& url : event->mimeData()->urls()) {
        if (url.isLocalFile()) {
            QString path = url.toLocalFile();
            QFileInfo info(path);
            if (info.isDir()) {
                addFolderToPlaylist(path);
            } else {
                files.append(path);
            }
        }
    }

    if (!files.isEmpty()) {
        addFilesToPlaylist(files);
    }
}

void MainWindow::onPlayPause() {
    if (m_audioEngine->isStopped()) {
        playCurrentTrack();
    } else {
        m_audioEngine->togglePlayPause();
    }
}

void MainWindow::onStop() {
    m_audioEngine->stop();
}

void MainWindow::onPrevious() {
    Playlist* playlist = m_playlistManager->currentPlaylist();
    if (!playlist || playlist->isEmpty()) {
        return;
    }

    // If we're more than 3 seconds in, restart the current track
    if (m_audioEngine->position() > 0.05) {
        m_audioEngine->seek(0.0);
        return;
    }

    Track track = playlist->previous();
    if (track.isValid()) {
        playTrack(playlist->currentIndex());
    }
}

void MainWindow::onNext() {
    Playlist* playlist = m_playlistManager->currentPlaylist();
    if (!playlist || playlist->isEmpty()) {
        return;
    }

    Track track = playlist->next();
    if (track.isValid()) {
        playTrack(playlist->currentIndex());
    }
}

void MainWindow::onSeek(double position) {
    m_audioEngine->seek(position);
}

void MainWindow::onTrackDoubleClicked(int index) {
    playTrack(index);
}

void MainWindow::onAddFiles() {
    QStringList files = QFileDialog::getOpenFileNames(
        this,
        "Add Music Files",
        QStandardPaths::writableLocation(QStandardPaths::MusicLocation),
        "Audio Files (*.mp3 *.wav *.ogg *.flac *.m4a *.aac *.wma);;All Files (*)"
    );

    if (!files.isEmpty()) {
        addFilesToPlaylist(files);
    }
}

void MainWindow::onAddFolder() {
    QString folder = QFileDialog::getExistingDirectory(
        this,
        "Add Music Folder",
        QStandardPaths::writableLocation(QStandardPaths::MusicLocation)
    );

    if (!folder.isEmpty()) {
        addFolderToPlaylist(folder);
    }
}

void MainWindow::onRemoveTrack(int index) {
    Playlist* playlist = m_playlistManager->currentPlaylist();
    if (playlist) {
        playlist->removeTrack(index);
    }
}

void MainWindow::onClearPlaylist() {
    Playlist* playlist = m_playlistManager->currentPlaylist();
    if (playlist) {
        int result = QMessageBox::question(
            this,
            "Clear Playlist",
            "Are you sure you want to clear the playlist?",
            QMessageBox::Yes | QMessageBox::No
        );

        if (result == QMessageBox::Yes) {
            m_audioEngine->stop();
            playlist->clear();
            m_trackInfo->clearTrack();
        }
    }
}

void MainWindow::onNewPlaylist() {
    bool ok;
    QString name = QInputDialog::getText(
        this,
        "New Playlist",
        "Playlist name:",
        QLineEdit::Normal,
        "New Playlist",
        &ok
    );

    if (ok && !name.isEmpty()) {
        m_playlistManager->createPlaylist(name);
    }
}

void MainWindow::onSavePlaylist() {
    Playlist* playlist = m_playlistManager->currentPlaylist();
    if (!playlist) {
        return;
    }

    QString fileName = QFileDialog::getSaveFileName(
        this,
        "Save Playlist",
        QStandardPaths::writableLocation(QStandardPaths::MusicLocation) + "/" + playlist->name() + ".json",
        "Playlist Files (*.json)"
    );

    if (!fileName.isEmpty()) {
        if (playlist->saveToFile(fileName)) {
            statusBar()->showMessage("Playlist saved", 3000);
        } else {
            QMessageBox::warning(this, "Error", "Failed to save playlist");
        }
    }
}

void MainWindow::onLoadPlaylist() {
    QString fileName = QFileDialog::getOpenFileName(
        this,
        "Load Playlist",
        QStandardPaths::writableLocation(QStandardPaths::MusicLocation),
        "Playlist Files (*.json)"
    );

    if (!fileName.isEmpty()) {
        Playlist* playlist = Playlist::loadFromFile(fileName, m_playlistManager);
        if (playlist) {
            m_playlistManager->addPlaylist(playlist);
            statusBar()->showMessage("Playlist loaded", 3000);
        } else {
            QMessageBox::warning(this, "Error", "Failed to load playlist");
        }
    }
}

void MainWindow::onPlaylistSelected(int index) {
    m_playlistManager->setCurrentPlaylist(index);
    m_playlistWidget->setCurrentPlaylist(m_playlistManager->currentPlaylist());
}

void MainWindow::onStateChanged(PlaybackState state) {
    m_controlBar->setPlaybackState(state);

    QString stateText;
    switch (state) {
        case PlaybackState::Playing:
            stateText = "Playing";
            break;
        case PlaybackState::Paused:
            stateText = "Paused";
            break;
        case PlaybackState::Stopped:
            stateText = "Stopped";
            break;
    }
    statusBar()->showMessage(stateText, 2000);
}

void MainWindow::onPositionChanged(double position) {
    m_trackInfo->setPosition(position);
}

void MainWindow::onTrackFinished() {
    Playlist* playlist = m_playlistManager->currentPlaylist();
    if (!playlist) {
        return;
    }

    Track nextTrack = playlist->next();
    if (nextTrack.isValid()) {
        playTrack(playlist->currentIndex());
    } else {
        m_trackInfo->setPosition(0.0);
    }
}

void MainWindow::onVolumeChanged(int volume) {
    m_volumeSlider->setVolume(volume);
}

void MainWindow::onAudioError(const QString& error) {
    statusBar()->showMessage("Error: " + error, 5000);
}

void MainWindow::onShuffleClicked() {
    Playlist* playlist = m_playlistManager->currentPlaylist();
    if (playlist) {
        playlist->setShuffle(!playlist->shuffleEnabled());
        m_controlBar->setShuffleEnabled(playlist->shuffleEnabled());
    }
}

void MainWindow::onRepeatClicked() {
    Playlist* playlist = m_playlistManager->currentPlaylist();
    if (!playlist) {
        return;
    }

    RepeatMode currentMode = playlist->repeatMode();
    RepeatMode newMode;

    switch (currentMode) {
        case RepeatMode::None:
            newMode = RepeatMode::All;
            break;
        case RepeatMode::All:
            newMode = RepeatMode::One;
            break;
        case RepeatMode::One:
            newMode = RepeatMode::None;
            break;
    }

    playlist->setRepeatMode(newMode);
    m_controlBar->setRepeatMode(newMode);
}

void MainWindow::loadSettings() {
    QSettings settings("Calla", "MusicPlayer");

    restoreGeometry(settings.value("geometry").toByteArray());
    restoreState(settings.value("windowState").toByteArray());

    int volume = settings.value("volume", 51).toInt();  // Default 51% as in image
    m_volumeSlider->setVolume(volume);
    m_audioEngine->setVolume(volume);

    // Load playlists
    QString playlistDir = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation) + "/playlists";
    m_playlistManager->loadFromDirectory(playlistDir);
}

void MainWindow::saveSettings() {
    QSettings settings("Calla", "MusicPlayer");

    settings.setValue("geometry", saveGeometry());
    settings.setValue("windowState", saveState());
    settings.setValue("volume", m_volumeSlider->volume());

    // Save playlists
    QString playlistDir = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation) + "/playlists";
    QDir().mkpath(playlistDir);
    m_playlistManager->saveToDirectory(playlistDir);
}

void MainWindow::playTrack(int index) {
    Playlist* playlist = m_playlistManager->currentPlaylist();
    if (!playlist || index < 0 || index >= playlist->count()) {
        return;
    }

    playlist->setCurrentIndex(index);
    Track track = playlist->track(index);

    if (!track.isValid()) {
        QMessageBox::warning(this, "Error", "Track file not found: " + track.filePath());
        return;
    }

    if (m_audioEngine->loadTrack(track.filePath())) {
        // Update duration from audio engine
        double duration = m_audioEngine->duration();
        if (duration > 0) {
            Track updatedTrack = track;
            updatedTrack.setDuration(duration);
            m_trackInfo->setTrack(updatedTrack);
            m_trackInfo->setDuration(duration);
        } else {
            m_trackInfo->setTrack(track);
        }

        m_audioEngine->play();
        m_playlistWidget->highlightTrack(index);

        setWindowTitle(QString("Calla - %1").arg(track.displayName()));
    }
}

void MainWindow::playCurrentTrack() {
    Playlist* playlist = m_playlistManager->currentPlaylist();
    if (!playlist || playlist->isEmpty()) {
        return;
    }

    int index = playlist->currentIndex();
    if (index < 0) {
        index = 0;
    }

    playTrack(index);
}

void MainWindow::addFilesToPlaylist(const QStringList& files) {
    Playlist* playlist = m_playlistManager->currentPlaylist();
    if (!playlist) {
        return;
    }

    int added = 0;
    for (const QString& file : files) {
        Track track(file);
        if (track.isValid()) {
            playlist->addTrack(track);
            added++;
        }
    }

    statusBar()->showMessage(QString("Added %1 track(s)").arg(added), 3000);
}

void MainWindow::addFolderToPlaylist(const QString& folderPath) {
    QDir dir(folderPath);
    QStringList filters;
    filters << "*.mp3" << "*.wav" << "*.ogg" << "*.flac" << "*.m4a" << "*.aac" << "*.wma";

    QStringList files;
    QFileInfoList entries = dir.entryInfoList(filters, QDir::Files, QDir::Name);
    for (const QFileInfo& info : entries) {
        files.append(info.absoluteFilePath());
    }

    // Also search subdirectories
    QFileInfoList subdirs = dir.entryInfoList(QDir::Dirs | QDir::NoDotAndDotDot);
    for (const QFileInfo& subdir : subdirs) {
        addFolderToPlaylist(subdir.absoluteFilePath());
    }

    if (!files.isEmpty()) {
        addFilesToPlaylist(files);
    }
}

void MainWindow::mousePressEvent(QMouseEvent* event) {
    if (event->button() == Qt::LeftButton) {
        m_dragging = true;
        m_dragPosition = event->globalPosition().toPoint() - frameGeometry().topLeft();
        event->accept();
    }
}

void MainWindow::mouseMoveEvent(QMouseEvent* event) {
    if (m_dragging && (event->buttons() & Qt::LeftButton)) {
        move(event->globalPosition().toPoint() - m_dragPosition);
        event->accept();
    }
}

void MainWindow::mouseReleaseEvent(QMouseEvent* event) {
    if (event->button() == Qt::LeftButton) {
        m_dragging = false;
    }
    QMainWindow::mouseReleaseEvent(event);
}

void MainWindow::keyPressEvent(QKeyEvent* event) {
    if (event->key() == Qt::Key_Escape) {
        close();
    } else {
        QMainWindow::keyPressEvent(event);
    }
}

void MainWindow::resizeEvent(QResizeEvent* event) {
    QMainWindow::resizeEvent(event);

    // Reposition close button
    if (m_closeButton && m_contentFrame) {
        m_closeButton->move(m_contentFrame->width() - 35, 5);
    }

    // Resize grain overlay
    if (m_grainOverlay) {
        m_grainOverlay->setGeometry(0, 0, width(), height());
    }
}
