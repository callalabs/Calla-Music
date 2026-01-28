#include "PlaylistWidget.h"
#include "core/Playlist.h"
#include "core/PlaylistManager.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QMenu>
#include <QMessageBox>
#include <QInputDialog>

PlaylistWidget::PlaylistWidget(QWidget* parent)
    : QWidget(parent)
    , m_playlistManager(nullptr)
    , m_currentPlaylist(nullptr)
{
    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(0, 5, 0, 0);
    mainLayout->setSpacing(5);

    // Playlist selector row
    QHBoxLayout* playlistRow = new QHBoxLayout();
    playlistRow->setSpacing(5);

    m_playlistCombo = new QComboBox(this);
    m_playlistCombo->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    m_playlistCombo->setStyleSheet(R"(
        QComboBox {
            background-color: #252729;
            border: 1px solid #333;
            border-radius: 3px;
            color: #c8c8c8;
            padding: 4px 8px;
            min-height: 18px;
            font-size: 10px;
        }
        QComboBox:hover {
            border-color: #4a9eff;
        }
        QComboBox::drop-down {
            border: none;
            width: 18px;
        }
        QComboBox::down-arrow {
            image: none;
            border-left: 3px solid transparent;
            border-right: 3px solid transparent;
            border-top: 4px solid #888;
        }
        QComboBox QAbstractItemView {
            background-color: #252729;
            border: 1px solid #333;
            selection-background-color: #2a82da;
            color: #c8c8c8;
            outline: none;
        }
    )");
    connect(m_playlistCombo, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &PlaylistWidget::onPlaylistComboChanged);

    m_newPlaylistButton = new QPushButton("+", this);
    m_newPlaylistButton->setFixedSize(24, 24);
    m_newPlaylistButton->setToolTip("New Playlist");
    m_newPlaylistButton->setStyleSheet(R"(
        QPushButton {
            background-color: #252729;
            border: 1px solid #333;
            border-radius: 3px;
            color: #888;
            font-size: 14px;
            font-weight: bold;
        }
        QPushButton:hover {
            background-color: #333;
            border-color: #4a9eff;
            color: #fff;
        }
    )");
    connect(m_newPlaylistButton, &QPushButton::clicked, this, &PlaylistWidget::newPlaylistRequested);

    playlistRow->addWidget(m_playlistCombo);
    playlistRow->addWidget(m_newPlaylistButton);
    mainLayout->addLayout(playlistRow);

    // Search bar
    m_searchEdit = new QLineEdit(this);
    m_searchEdit->setPlaceholderText("Search tracks...");
    m_searchEdit->setClearButtonEnabled(true);
    m_searchEdit->setStyleSheet(R"(
        QLineEdit {
            background-color: #252729;
            border: 1px solid #333;
            border-radius: 3px;
            color: #888;
            padding: 5px 8px;
            font-size: 10px;
        }
        QLineEdit:focus {
            border-color: #4a9eff;
            color: #c8c8c8;
        }
    )");
    connect(m_searchEdit, &QLineEdit::textChanged, this, &PlaylistWidget::onSearchTextChanged);
    mainLayout->addWidget(m_searchEdit);

    // Track list
    m_listWidget = new QListWidget(this);
    m_listWidget->setAlternatingRowColors(false);
    m_listWidget->setSelectionMode(QAbstractItemView::ExtendedSelection);
    m_listWidget->setContextMenuPolicy(Qt::CustomContextMenu);
    m_listWidget->setDragDropMode(QAbstractItemView::InternalMove);
    m_listWidget->setStyleSheet(R"(
        QListWidget {
            background-color: #1c1e20;
            border: 1px solid #333;
            border-radius: 3px;
            color: #888;
            outline: none;
            font-size: 10px;
        }
        QListWidget::item {
            padding: 5px 8px;
            border: none;
        }
        QListWidget::item:selected {
            background-color: #2a82da;
            color: #fff;
        }
        QListWidget::item:hover:!selected {
            background-color: #252729;
        }
    )");
    connect(m_listWidget, &QListWidget::itemDoubleClicked, this, &PlaylistWidget::onItemDoubleClicked);
    connect(m_listWidget, &QListWidget::customContextMenuRequested, this, &PlaylistWidget::onContextMenu);
    mainLayout->addWidget(m_listWidget, 1);

    // Bottom buttons
    QHBoxLayout* buttonLayout = new QHBoxLayout();
    buttonLayout->setSpacing(5);

    m_addButton = new QPushButton("Add Files", this);
    m_addButton->setToolTip("Add music files to playlist");
    m_addButton->setStyleSheet(R"(
        QPushButton {
            background-color: #252729;
            border: 1px solid #333;
            border-radius: 3px;
            color: #888;
            padding: 5px 10px;
            font-size: 10px;
        }
        QPushButton:hover {
            background-color: #333;
            border-color: #4a9eff;
            color: #fff;
        }
    )");
    connect(m_addButton, &QPushButton::clicked, this, &PlaylistWidget::addFilesRequested);

    m_removeButton = new QPushButton("Remove", this);
    m_removeButton->setToolTip("Remove selected tracks");
    m_removeButton->setStyleSheet(R"(
        QPushButton {
            background-color: #252729;
            border: 1px solid #333;
            border-radius: 3px;
            color: #888;
            padding: 5px 10px;
            font-size: 10px;
        }
        QPushButton:hover {
            background-color: #333;
            border-color: #4a9eff;
            color: #fff;
        }
    )");
    connect(m_removeButton, &QPushButton::clicked, [this]() {
        QList<QListWidgetItem*> selected = m_listWidget->selectedItems();
        for (int i = selected.size() - 1; i >= 0; --i) {
            int row = m_listWidget->row(selected[i]);
            if (row >= 0 && row < m_filteredIndices.size()) {
                emit removeTrackRequested(m_filteredIndices[row]);
            }
        }
    });

    buttonLayout->addWidget(m_addButton);
    buttonLayout->addWidget(m_removeButton);
    buttonLayout->addStretch();
    mainLayout->addLayout(buttonLayout);
}

void PlaylistWidget::setPlaylistManager(PlaylistManager* manager) {
    m_playlistManager = manager;
    updatePlaylistCombo();

    if (manager) {
        connect(manager, &PlaylistManager::playlistAdded, this, &PlaylistWidget::updatePlaylistCombo);
        connect(manager, &PlaylistManager::playlistRemoved, this, &PlaylistWidget::updatePlaylistCombo);
        connect(manager, &PlaylistManager::currentPlaylistChanged, this, &PlaylistWidget::setCurrentPlaylist);
    }
}

void PlaylistWidget::setCurrentPlaylist(Playlist* playlist) {
    if (m_currentPlaylist) {
        disconnect(m_currentPlaylist, nullptr, this, nullptr);
    }

    m_currentPlaylist = playlist;

    if (playlist) {
        connect(playlist, &Playlist::trackAdded, this, &PlaylistWidget::refreshList);
        connect(playlist, &Playlist::trackRemoved, this, &PlaylistWidget::refreshList);
        connect(playlist, &Playlist::trackMoved, this, &PlaylistWidget::refreshList);
        connect(playlist, &Playlist::playlistCleared, this, &PlaylistWidget::refreshList);
        connect(playlist, &Playlist::currentIndexChanged, this, &PlaylistWidget::highlightTrack);
    }

    refreshList();
}

void PlaylistWidget::highlightTrack(int index) {
    // Find the list widget row for this playlist index
    for (int i = 0; i < m_filteredIndices.size(); ++i) {
        if (m_filteredIndices[i] == index) {
            m_listWidget->setCurrentRow(i);
            return;
        }
    }
}

void PlaylistWidget::clearHighlight() {
    m_listWidget->clearSelection();
}

void PlaylistWidget::onSearchTextChanged(const QString& text) {
    Q_UNUSED(text);
    refreshList();
}

void PlaylistWidget::onItemDoubleClicked(QListWidgetItem* item) {
    int row = m_listWidget->row(item);
    if (row >= 0 && row < m_filteredIndices.size()) {
        emit trackDoubleClicked(m_filteredIndices[row]);
    }
}

void PlaylistWidget::onContextMenu(const QPoint& pos) {
    QMenu menu(this);
    menu.setStyleSheet(R"(
        QMenu {
            background-color: #1c1e20;
            border: 1px solid #2a3a4a;
            color: #c8c8c8;
            padding: 5px;
        }
        QMenu::item {
            padding: 8px 25px 8px 20px;
            border-radius: 3px;
        }
        QMenu::item:selected {
            background-color: #2a82da;
        }
        QMenu::separator {
            height: 1px;
            background: #2a3a4a;
            margin: 5px 10px;
        }
    )");

    QAction* addFilesAction = menu.addAction("Add Files...");
    connect(addFilesAction, &QAction::triggered, this, &PlaylistWidget::addFilesRequested);

    QAction* addFolderAction = menu.addAction("Add Folder...");
    connect(addFolderAction, &QAction::triggered, this, &PlaylistWidget::addFolderRequested);

    menu.addSeparator();

    QAction* removeAction = menu.addAction("Remove Selected");
    removeAction->setEnabled(!m_listWidget->selectedItems().isEmpty());
    connect(removeAction, &QAction::triggered, [this]() {
        QList<QListWidgetItem*> selected = m_listWidget->selectedItems();
        for (int i = selected.size() - 1; i >= 0; --i) {
            int row = m_listWidget->row(selected[i]);
            if (row >= 0 && row < m_filteredIndices.size()) {
                emit removeTrackRequested(m_filteredIndices[row]);
            }
        }
    });

    QAction* clearAction = menu.addAction("Clear Playlist");
    connect(clearAction, &QAction::triggered, this, &PlaylistWidget::clearPlaylistRequested);

    menu.addSeparator();

    QAction* saveAction = menu.addAction("Save Playlist...");
    connect(saveAction, &QAction::triggered, this, &PlaylistWidget::savePlaylistRequested);

    QAction* loadAction = menu.addAction("Load Playlist...");
    connect(loadAction, &QAction::triggered, this, &PlaylistWidget::loadPlaylistRequested);

    menu.exec(m_listWidget->mapToGlobal(pos));
}

void PlaylistWidget::refreshList() {
    m_listWidget->clear();
    m_filteredIndices.clear();

    if (!m_currentPlaylist) {
        return;
    }

    QString searchText = m_searchEdit->text().trimmed();
    QVector<int> indices;

    if (searchText.isEmpty()) {
        // Show all tracks
        for (int i = 0; i < m_currentPlaylist->count(); ++i) {
            indices.append(i);
        }
    } else {
        // Show only matching tracks
        indices = m_currentPlaylist->search(searchText);
    }

    for (int idx : indices) {
        Track track = m_currentPlaylist->track(idx);
        QString displayText = QString("%1. %2  [%3]")
            .arg(idx + 1, 3)
            .arg(track.displayName())
            .arg(track.durationString());

        QListWidgetItem* item = new QListWidgetItem(displayText);
        item->setData(Qt::UserRole, idx);
        m_listWidget->addItem(item);
        m_filteredIndices.append(idx);
    }

    // Highlight current track
    if (m_currentPlaylist->currentIndex() >= 0) {
        highlightTrack(m_currentPlaylist->currentIndex());
    }
}

void PlaylistWidget::onPlaylistComboChanged(int index) {
    if (m_playlistManager && index >= 0) {
        emit playlistSelected(index);
    }
}

void PlaylistWidget::updatePlaylistCombo() {
    m_playlistCombo->blockSignals(true);
    m_playlistCombo->clear();

    if (m_playlistManager) {
        for (int i = 0; i < m_playlistManager->count(); ++i) {
            Playlist* p = m_playlistManager->playlist(i);
            m_playlistCombo->addItem(p->name());
        }
        m_playlistCombo->setCurrentIndex(m_playlistManager->currentPlaylistIndex());
    }

    m_playlistCombo->blockSignals(false);
}
