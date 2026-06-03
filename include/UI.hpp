#pragma once
#include <string>
#include "MusicLibrary.hpp"
#include "PlaylistManager.hpp"
#include "MusicPlayer.hpp"
#include "FileStorage.hpp"

// Console-based user interface
// Handles all user interaction, input parsing, and menu navigation
class UI {
private:
    MusicLibrary& library;
    PlaylistManager& playlistManager;
    MusicPlayer& player;
    FileStorage& storage;
    bool running;

    // ── Menu printers ──────────────────────────────────
    void printMainMenu() const;
    void printLibraryMenu() const;
    void printPlaylistMenu() const;
    void printPlaybackMenu() const;

    // ── Input helpers ──────────────────────────────────
    std::string readLine(const std::string& prompt) const;
    int readInt(const std::string& prompt, int min, int max) const;
    int readMenuChoice(int min, int max) const;

    // ── Library sub-handlers ──────────────────────────
    void handleAddSong();
    void handleDeleteSong();
    void handleSearchSongs();
    void handleSortSongs();
    void handleEditSong();
    void handleViewLibrary();

    // ── Playlist sub-handlers ─────────────────────────
    void handleCreateManualPlaylist();
    void handleCreateSmartPlaylist();
    void handleDeletePlaylist();
    void handleAddSongToPlaylist();
    void handleRemoveSongFromPlaylist();
    void handleViewPlaylist();
    void handleViewAllPlaylists();

    // ── Playback sub-handlers ─────────────────────────
    void handlePlayFromLibrary();
    void handlePlayFromPlaylist();
    void handlePlaybackControls();

    // ── Top-level menu handlers ───────────────────────
    void handleLibraryMenu();
    void handlePlaylistMenu();
    void handlePlaybackMenu();

    // ── Utilities ─────────────────────────────────────
    void saveAll() const;
    void printSeparator() const;
    void printHeader(const std::string& title) const;

public:
    UI(MusicLibrary& lib, PlaylistManager& pm, MusicPlayer& mp, FileStorage& fs);

    void run(); // main event loop
};
