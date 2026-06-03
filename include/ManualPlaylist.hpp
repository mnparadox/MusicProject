#pragma once
#include "Playlist.hpp"

// A playlist where songs are added/removed manually by the user
// Demonstrates: Inheritance from Playlist
class ManualPlaylist : public Playlist {
public:
    explicit ManualPlaylist(const std::string& name);

    // Add/remove songs
    void addSong(std::shared_ptr<Song> song);
    void removeSong(const std::string& filePath);

    // Overrides from Playlist
    std::string getType() const override;
    void display() const override;
    std::string serialize() const override;

    // Deserialize from saved file
    static std::unique_ptr<ManualPlaylist> deserialize(
        const std::string& line,
        const std::vector<std::shared_ptr<Song>>& allSongs);
};
