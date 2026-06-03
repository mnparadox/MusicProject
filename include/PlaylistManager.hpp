#pragma once
#include <vector>
#include <memory>
#include <string>
#include "Playlist.hpp"
#include "ManualPlaylist.hpp"
#include "SmartPlaylist.hpp"
#include "MusicLibrary.hpp"

// Manages all playlists (both manual and smart)
class PlaylistManager {
private:
    // Stores polymorphically — base class pointer to both subtypes
    std::vector<std::unique_ptr<Playlist>> playlists;

public:
    PlaylistManager() = default;

    // Create playlists
    bool createManualPlaylist(const std::string& name);
    bool createSmartPlaylist(const std::string& name, SmartRule rule,
                             const std::string& keyword,
                             const std::vector<std::shared_ptr<Song>>& allSongs);

    // Delete
    bool deletePlaylist(const std::string& name);

    // Song management for manual playlists
    bool addSongToPlaylist(const std::string& playlistName, std::shared_ptr<Song> song);
    bool removeSongFromPlaylist(const std::string& playlistName,
                                const std::string& filePath);

    // Remove song from all playlists (when song is deleted from library)
    void removeSongFromAll(const std::string& filePath);

    // Refresh all smart playlists when library changes
    void refreshSmartPlaylists(const std::vector<std::shared_ptr<Song>>& allSongs);

    // Lookup
    Playlist* findPlaylist(const std::string& name) const;
    const std::vector<std::unique_ptr<Playlist>>& getPlaylists() const;
    int getPlaylistCount() const;

    // Display
    void displayAll() const;
};
