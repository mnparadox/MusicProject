#pragma once
#include <string>
#include <vector>
#include <memory>
#include "Song.hpp"

// Abstract base class for all playlist types
// Demonstrates: Abstraction, Polymorphism
class Playlist {
protected:
    std::string name;
    std::vector<std::shared_ptr<Song>> songs;

public:
    explicit Playlist(const std::string& name);
    virtual ~Playlist() = default;

    // Getters
    std::string getName() const;
    const std::vector<std::shared_ptr<Song>>& getSongs() const;
    int getSongCount() const;

    // Pure virtual methods — subclasses must implement
    virtual std::string getType() const = 0;
    virtual void display() const = 0;
    virtual std::string serialize() const = 0;

    // Common operations
    bool containsSong(const std::string& filePath) const;
    void removeSongByPath(const std::string& filePath);
    void displaySongs() const;
};
