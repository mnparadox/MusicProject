#include "UI.hpp"
#include <iostream>
#include <limits>
#include <sstream>
#include <algorithm>

// ─────────────────────────────────────────────────────────────
//  Constructor
// ─────────────────────────────────────────────────────────────

UI::UI(MusicLibrary& lib, PlaylistManager& pm, MusicPlayer& mp, FileStorage& fs)
    : library(lib), playlistManager(pm), player(mp), storage(fs), running(true) {}

// ─────────────────────────────────────────────────────────────
//  Public entry point
// ─────────────────────────────────────────────────────────────

void UI::run() {
    std::cout << "\n";
    printHeader("MUSIC LIBRARY MANAGEMENT SYSTEM");
    std::cout << "  Data loaded from: "
              << storage.getSongsFilePath() << " & "
              << storage.getPlaylistsFilePath() << "\n";
    std::cout << "  Library: " << library.getSongCount() << " songs | "
              << "Playlists: " << playlistManager.getPlaylistCount() << "\n";

    while (running) {
        printMainMenu();
        int choice = readMenuChoice(0, 4);
        switch (choice) {
            case 1: handleLibraryMenu();   break;
            case 2: handlePlaylistMenu();  break;
            case 3: handlePlaybackMenu();  break;
            case 4: saveAll();
                    std::cout << "  Data saved. Goodbye!\n\n";
                    running = false;
                    break;
            case 0: running = false;       break;
        }
    }
}

// ─────────────────────────────────────────────────────────────
//  Menu printers
// ─────────────────────────────────────────────────────────────

void UI::printMainMenu() const {
    printSeparator();
    std::cout << "  MAIN MENU\n";
    printSeparator();
    std::cout << "  1. Library Management\n"
              << "  2. Playlist Management\n"
              << "  3. Playback Controls\n"
              << "  4. Save & Exit\n"
              << "  0. Exit without saving\n";
    printSeparator();
}

void UI::printLibraryMenu() const {
    printSeparator();
    std::cout << "  LIBRARY MENU\n";
    printSeparator();
    std::cout << "  1. View all songs\n"
              << "  2. Add song\n"
              << "  3. Delete song\n"
              << "  4. Search songs\n"
              << "  5. Sort songs\n"
              << "  6. Edit song\n"
              << "  0. Back\n";
    printSeparator();
}

void UI::printPlaylistMenu() const {
    printSeparator();
    std::cout << "  PLAYLIST MENU\n";
    printSeparator();
    std::cout << "  1. View all playlists\n"
              << "  2. View a playlist\n"
              << "  3. Create manual playlist\n"
              << "  4. Create smart playlist\n"
              << "  5. Delete playlist\n"
              << "  6. Add song to playlist\n"
              << "  7. Remove song from playlist\n"
              << "  0. Back\n";
    printSeparator();
}

void UI::printPlaybackMenu() const {
    printSeparator();
    std::cout << "  PLAYBACK MENU\n";
    printSeparator();
    player.displayStatus();
    printSeparator();
    std::cout << "  1. Play from library\n"
              << "  2. Play from playlist\n"
              << "  3. Playback controls\n"
              << "  4. View queue\n"
              << "  0. Back\n";
    printSeparator();
}

// ─────────────────────────────────────────────────────────────
//  Input helpers
// ─────────────────────────────────────────────────────────────

std::string UI::readLine(const std::string& prompt) const {
    std::cout << "  " << prompt;
    std::string line;
    std::getline(std::cin, line);
    return line;
}

int UI::readInt(const std::string& prompt, int min, int max) const {
    int value = 0;
    while (true) {
        std::cout << "  " << prompt;
        std::string input;
        std::getline(std::cin, input);
        try {
            value = std::stoi(input);
            if (value >= min && value <= max) break;
            std::cout << "  Please enter a number between " << min
                      << " and " << max << ".\n";
        } catch (...) {
            std::cout << "  Invalid input. Please enter a number.\n";
        }
    }
    return value;
}

int UI::readMenuChoice(int min, int max) const {
    return readInt("Enter choice: ", min, max);
}

// ─────────────────────────────────────────────────────────────
//  Library sub-handlers
// ─────────────────────────────────────────────────────────────

void UI::handleViewLibrary() {
    printHeader("ALL SONGS (" + std::to_string(library.getSongCount()) + ")");
    library.displayAll();
}

void UI::handleAddSong() {
    printHeader("ADD SONG");
    std::string title  = readLine("Title   : ");
    std::string artist = readLine("Artist  : ");
    std::string path   = readLine("File path (e.g. /music/song.mp3): ");
    int duration = readInt("Duration (seconds): ", 0, 36000);

    if (title.empty() || path.empty()) {
        std::cout << "  Title and file path cannot be empty.\n";
        return;
    }

    if (library.addSong(title, artist, path, duration)) {
        playlistManager.refreshSmartPlaylists(library.getSongs());
        std::cout << "  Song added successfully.\n";
    } else {
        std::cout << "  A song with this file path already exists.\n";
    }
}

void UI::handleDeleteSong() {
    if (library.isEmpty()) { std::cout << "  Library is empty.\n"; return; }
    printHeader("DELETE SONG");
    library.displayAll();
    std::string path = readLine("Enter file path to delete: ");

    auto song = library.findByPath(path);
    if (!song) { std::cout << "  Song not found.\n"; return; }

    playlistManager.removeSongFromAll(path);
    player.clearQueue(); // stop if playing
    library.removeSong(path);
    playlistManager.refreshSmartPlaylists(library.getSongs());
    std::cout << "  Song deleted.\n";
}

void UI::handleSearchSongs() {
    printHeader("SEARCH SONGS");
    std::cout << "  1. Search by title\n  2. Search by artist\n";
    int choice = readMenuChoice(1, 2);
    std::string query = readLine("Enter search keyword: ");

    std::vector<std::shared_ptr<Song>> results;
    if (choice == 1) results = library.searchByTitle(query);
    else             results = library.searchByArtist(query);

    std::cout << "\n  Results (" << results.size() << "):\n";
    library.displaySearchResults(results);
}

void UI::handleSortSongs() {
    printHeader("SORT LIBRARY");
    std::cout << "  1. Sort by title\n  2. Sort by artist\n";
    int choice = readMenuChoice(1, 2);
    if (choice == 1) { library.sortByTitle();  std::cout << "  Sorted by title.\n"; }
    else             { library.sortByArtist(); std::cout << "  Sorted by artist.\n"; }
}

void UI::handleEditSong() {
    if (library.isEmpty()) { std::cout << "  Library is empty.\n"; return; }
    printHeader("EDIT SONG");
    library.displayAll();
    std::string path = readLine("Enter file path to edit: ");

    auto song = library.findByPath(path);
    if (!song) { std::cout << "  Song not found.\n"; return; }

    std::cout << "  Current title : " << song->getTitle() << "\n";
    std::string newTitle = readLine("New title (leave blank to keep): ");
    std::cout << "  Current artist: " << song->getArtist() << "\n";
    std::string newArtist = readLine("New artist (leave blank to keep): ");

    if (!newTitle.empty())  song->setTitle(newTitle);
    if (!newArtist.empty()) song->setArtist(newArtist);

    playlistManager.refreshSmartPlaylists(library.getSongs());
    std::cout << "  Song updated.\n";
}

// ─────────────────────────────────────────────────────────────
//  Playlist sub-handlers
// ─────────────────────────────────────────────────────────────

void UI::handleViewAllPlaylists() {
    printHeader("ALL PLAYLISTS (" + std::to_string(playlistManager.getPlaylistCount()) + ")");
    playlistManager.displayAll();
}

void UI::handleViewPlaylist() {
    if (playlistManager.getPlaylistCount() == 0) {
        std::cout << "  No playlists.\n"; return;
    }
    printHeader("VIEW PLAYLIST");
    playlistManager.displayAll();
    std::string name = readLine("Enter playlist name: ");
    Playlist* pl = playlistManager.findPlaylist(name);
    if (!pl) { std::cout << "  Playlist not found.\n"; return; }
    pl->display();
}

void UI::handleCreateManualPlaylist() {
    printHeader("CREATE MANUAL PLAYLIST");
    std::string name = readLine("Playlist name: ");
    if (name.empty()) { std::cout << "  Name cannot be empty.\n"; return; }
    if (playlistManager.createManualPlaylist(name))
        std::cout << "  Manual playlist \"" << name << "\" created.\n";
    else
        std::cout << "  A playlist with this name already exists.\n";
}

void UI::handleCreateSmartPlaylist() {
    printHeader("CREATE SMART PLAYLIST");
    std::string name = readLine("Playlist name: ");
    if (name.empty()) { std::cout << "  Name cannot be empty.\n"; return; }

    std::cout << "  Rule type:\n  1. Title contains\n  2. Artist contains\n";
    int ruleChoice = readMenuChoice(1, 2);
    SmartRule rule = (ruleChoice == 1) ? SmartRule::TITLE_CONTAINS
                                       : SmartRule::ARTIST_CONTAINS;
    std::string keyword = readLine("Keyword: ");
    if (keyword.empty()) { std::cout << "  Keyword cannot be empty.\n"; return; }

    if (playlistManager.createSmartPlaylist(name, rule, keyword, library.getSongs()))
        std::cout << "  Smart playlist \"" << name << "\" created.\n";
    else
        std::cout << "  A playlist with this name already exists.\n";
}

void UI::handleDeletePlaylist() {
    if (playlistManager.getPlaylistCount() == 0) {
        std::cout << "  No playlists.\n"; return;
    }
    printHeader("DELETE PLAYLIST");
    playlistManager.displayAll();
    std::string name = readLine("Enter playlist name to delete: ");
    if (playlistManager.deletePlaylist(name))
        std::cout << "  Playlist deleted.\n";
    else
        std::cout << "  Playlist not found.\n";
}

void UI::handleAddSongToPlaylist() {
    if (library.isEmpty()) { std::cout << "  Library is empty.\n"; return; }
    if (playlistManager.getPlaylistCount() == 0) {
        std::cout << "  No playlists.\n"; return;
    }
    printHeader("ADD SONG TO PLAYLIST");
    library.displayAll();
    std::string path = readLine("Enter song file path: ");
    auto song = library.findByPath(path);
    if (!song) { std::cout << "  Song not found.\n"; return; }

    playlistManager.displayAll();
    std::string plName = readLine("Enter playlist name: ");
    if (playlistManager.addSongToPlaylist(plName, song))
        std::cout << "  Song added to playlist.\n";
    else
        std::cout << "  Failed (playlist not found or is a smart playlist).\n";
}

void UI::handleRemoveSongFromPlaylist() {
    if (playlistManager.getPlaylistCount() == 0) {
        std::cout << "  No playlists.\n"; return;
    }
    printHeader("REMOVE SONG FROM PLAYLIST");
    playlistManager.displayAll();
    std::string plName = readLine("Enter playlist name: ");
    Playlist* pl = playlistManager.findPlaylist(plName);
    if (!pl) { std::cout << "  Playlist not found.\n"; return; }

    pl->displaySongs();
    std::string path = readLine("Enter song file path to remove: ");
    if (playlistManager.removeSongFromPlaylist(plName, path))
        std::cout << "  Song removed from playlist.\n";
    else
        std::cout << "  Failed (song not found or playlist is smart).\n";
}

// ─────────────────────────────────────────────────────────────
//  Playback sub-handlers
// ─────────────────────────────────────────────────────────────

void UI::handlePlayFromLibrary() {
    if (library.isEmpty()) { std::cout << "  Library is empty.\n"; return; }
    printHeader("PLAY FROM LIBRARY");
    library.displayAll();
    std::string path = readLine("Enter file path to start playing (or leave blank for first): ");

    std::vector<std::shared_ptr<Song>> queue = library.getSongs();
    player.loadQueue(queue);

    if (!path.empty()) {
        // Seek to requested song
        for (int i = 0; i < static_cast<int>(queue.size()); ++i) {
            if (queue[i]->getFilePath() == path) {
                // Rebuild queue starting from that song
                std::vector<std::shared_ptr<Song>> reordered;
                for (int j = i; j < static_cast<int>(queue.size()); ++j)
                    reordered.push_back(queue[j]);
                for (int j = 0; j < i; ++j)
                    reordered.push_back(queue[j]);
                player.loadQueue(reordered);
                break;
            }
        }
    }
    player.play();
}

void UI::handlePlayFromPlaylist() {
    if (playlistManager.getPlaylistCount() == 0) {
        std::cout << "  No playlists.\n"; return;
    }
    printHeader("PLAY FROM PLAYLIST");
    playlistManager.displayAll();
    std::string name = readLine("Enter playlist name: ");
    Playlist* pl = playlistManager.findPlaylist(name);
    if (!pl) { std::cout << "  Playlist not found.\n"; return; }
    if (pl->getSongCount() == 0) { std::cout << "  Playlist is empty.\n"; return; }

    player.loadQueue(pl->getSongs());
    player.play();
}

void UI::handlePlaybackControls() {
    bool back = false;
    while (!back) {
        printSeparator();
        std::cout << "  PLAYBACK CONTROLS\n";
        printSeparator();
        player.displayStatus();
        printSeparator();
        std::cout << "  1. Play / Resume\n"
                  << "  2. Pause\n"
                  << "  3. Stop\n"
                  << "  4. Next\n"
                  << "  5. Previous\n"
                  << "  6. Toggle Shuffle\n"
                  << "  7. Toggle Repeat\n"
                  << "  0. Back\n";
        printSeparator();
        int choice = readMenuChoice(0, 7);
        switch (choice) {
            case 1:
                if (player.getState() == PlaybackState::PAUSED) player.resume();
                else player.play();
                break;
            case 2: player.pause();    break;
            case 3: player.stop();     break;
            case 4: player.next();     break;
            case 5: player.previous(); break;
            case 6: player.toggleShuffle(); break;
            case 7: player.toggleRepeat();  break;
            case 0: back = true;       break;
        }
    }
}

// ─────────────────────────────────────────────────────────────
//  Top-level menu handlers
// ─────────────────────────────────────────────────────────────

void UI::handleLibraryMenu() {
    bool back = false;
    while (!back) {
        printLibraryMenu();
        int choice = readMenuChoice(0, 6);
        switch (choice) {
            case 1: handleViewLibrary();  break;
            case 2: handleAddSong();      break;
            case 3: handleDeleteSong();   break;
            case 4: handleSearchSongs();  break;
            case 5: handleSortSongs();    break;
            case 6: handleEditSong();     break;
            case 0: back = true;          break;
        }
    }
}

void UI::handlePlaylistMenu() {
    bool back = false;
    while (!back) {
        printPlaylistMenu();
        int choice = readMenuChoice(0, 7);
        switch (choice) {
            case 1: handleViewAllPlaylists();       break;
            case 2: handleViewPlaylist();           break;
            case 3: handleCreateManualPlaylist();   break;
            case 4: handleCreateSmartPlaylist();    break;
            case 5: handleDeletePlaylist();         break;
            case 6: handleAddSongToPlaylist();      break;
            case 7: handleRemoveSongFromPlaylist();  break;
            case 0: back = true;                    break;
        }
    }
}

void UI::handlePlaybackMenu() {
    bool back = false;
    while (!back) {
        printPlaybackMenu();
        int choice = readMenuChoice(0, 4);
        switch (choice) {
            case 1: handlePlayFromLibrary();   break;
            case 2: handlePlayFromPlaylist();  break;
            case 3: handlePlaybackControls();  break;
            case 4: player.displayQueue();     break;
            case 0: back = true;               break;
        }
    }
}

// ─────────────────────────────────────────────────────────────
//  Utilities
// ─────────────────────────────────────────────────────────────

void UI::saveAll() const {
    storage.saveSongs(library.getSongs());
    storage.savePlaylists(playlistManager.getPlaylists());
}

void UI::printSeparator() const {
    std::cout << "  " << std::string(50, '-') << "\n";
}

void UI::printHeader(const std::string& title) const {
    printSeparator();
    std::cout << "  " << title << "\n";
    printSeparator();
}
