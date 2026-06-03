#include <iostream>
#include "MusicLibrary.hpp"
#include "PlaylistManager.hpp"
#include "MusicPlayer.hpp"
#include "FileStorage.hpp"
#include "UI.hpp"

int main() {
    // ── Instantiate core components ───────────────────────────
    MusicLibrary   library;
    PlaylistManager playlistManager;
    MusicPlayer    player;
    FileStorage    storage("data/songs.txt", "data/playlists.txt");

    // ── Load saved data ───────────────────────────────────────
    try {
        std::vector<std::shared_ptr<Song>> savedSongs = storage.loadSongs();
        for (const auto& song : savedSongs) {
            library.addSong(song->getTitle(), song->getArtist(),
                            song->getFilePath(), song->getDurationSeconds());
        }
        storage.loadPlaylists(playlistManager, library.getSongs());
        // Refresh smart playlists against loaded library
        playlistManager.refreshSmartPlaylists(library.getSongs());
    } catch (const std::exception& e) {
        std::cerr << "[WARNING] Error loading data: " << e.what() << "\n";
    }

    // ── Run console UI ────────────────────────────────────────
    UI ui(library, playlistManager, player, storage);
    ui.run();

    // ── Auto-save on exit ─────────────────────────────────────
    try {
        storage.saveSongs(library.getSongs());
        storage.savePlaylists(playlistManager.getPlaylists());
    } catch (const std::exception& e) {
        std::cerr << "[WARNING] Error saving data: " << e.what() << "\n";
    }

    return 0;
}
