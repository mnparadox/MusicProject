#pragma once
#include "Playlist.hpp"

// Rule types for smart playlists
enum class SmartRule {
    TITLE_CONTAINS,
    ARTIST_CONTAINS
};

// A playlist that auto-populates based on a keyword rule
// Demonstrates: Inheritance + Polymorphism
class SmartPlaylist : public Playlist {
private:
    SmartRule rule;
    std::string keyword;

public:
    SmartPlaylist(const std::string& name, SmartRule rule, const std::string& keyword);

    // Apply rule against all songs to refresh the playlist
    void refresh(const std::vector<std::shared_ptr<Song>>& allSongs);

    // Getters for rule info
    SmartRule getRule() const;
    std::string getKeyword() const;
    std::string getRuleString() const; // "title" or "artist"

    // Overrides from Playlist
    std::string getType() const override;
    void display() const override;
    std::string serialize() const override;

    // Deserialize from saved file
    static std::unique_ptr<SmartPlaylist> deserialize(const std::string& line);
};
