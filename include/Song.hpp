#pragma once
#include <string>
#include <iostream>

// Represents a single song in the music library
class Song {
private:
    std::string title;
    std::string artist;
    std::string filePath;
    int durationSeconds; // duration in seconds

public:
    // Constructors
    Song();
    Song(const std::string& title, const std::string& artist,
         const std::string& filePath, int durationSeconds);

    // Getters
    std::string getTitle() const;
    std::string getArtist() const;
    std::string getFilePath() const;
    int getDurationSeconds() const;
    std::string getFormattedDuration() const; // returns "mm:ss"

    // Setters
    void setTitle(const std::string& title);
    void setArtist(const std::string& artist);

    // Comparison and display
    bool operator==(const Song& other) const;
    void display() const;

    // Serialization: "title|artist|filePath|duration"
    std::string serialize() const;
    static Song deserialize(const std::string& line);
};
