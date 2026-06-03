#pragma once
#include <string>
#include <vector>
#include <memory>
#include "Song.hpp"
#include "Playlist.hpp"
#include "MusicLibrary.hpp"
#include "PlaylistManager.hpp"

// Handles reading and writing data to disk
// Demonstrates: File I/O, Exception Handling
class FileStorage {
private:
    std::string songsFilePath;
    std::string playlistsFilePath;

    // Ensure parent directory exists
    void ensureDirectoryExists(const std::string& path) const;

public:
    FileStorage(const std::string& songsFile = "data/songs.txt",
                const std::string& playlistsFile = "data/playlists.txt");

    // Save
    void saveSongs(const std::vector<std::shared_ptr<Song>>& songs) const;
    void savePlaylists(const std::vector<std::unique_ptr<Playlist>>& playlists) const;

    // Load
    std::vector<std::shared_ptr<Song>> loadSongs() const;
    void loadPlaylists(PlaylistManager& manager,
                       const std::vector<std::shared_ptr<Song>>& allSongs) const;

    // Helpers
    std::string getSongsFilePath() const;
    std::string getPlaylistsFilePath() const;
};
