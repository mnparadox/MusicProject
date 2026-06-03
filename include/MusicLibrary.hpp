#pragma once
#include <vector>
#include <string>
#include <memory>
#include <map>
#include "Song.hpp"

// Manages the full collection of songs
// Uses std::map (hash-like lookup by file path) and std::vector for ordered list
class MusicLibrary {
private:
    std::vector<std::shared_ptr<Song>> songs;
    std::map<std::string, std::shared_ptr<Song>> songIndex; // filePath -> Song

public:
    MusicLibrary() = default;

    // Add / Remove
    bool addSong(const std::string& title, const std::string& artist,
                 const std::string& filePath, int durationSeconds);
    bool removeSong(const std::string& filePath);

    // Lookup
    std::shared_ptr<Song> findByPath(const std::string& filePath) const;

    // Search
    std::vector<std::shared_ptr<Song>> searchByTitle(const std::string& query) const;
    std::vector<std::shared_ptr<Song>> searchByArtist(const std::string& query) const;

    // Sorting (modifies internal order)
    void sortByTitle();
    void sortByArtist();

    // Access
    const std::vector<std::shared_ptr<Song>>& getSongs() const;
    int getSongCount() const;
    bool isEmpty() const;

    // Display
    void displayAll() const;
    void displaySearchResults(const std::vector<std::shared_ptr<Song>>& results) const;
};
