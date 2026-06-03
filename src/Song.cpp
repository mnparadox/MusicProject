#include "Song.hpp"
#include <sstream>
#include <iomanip>
#include <vector>
#include <stdexcept>

Song::Song()
    : title("Unknown"), artist("Unknown"), filePath(""), durationSeconds(0) {}

Song::Song(const std::string& title, const std::string& artist,
           const std::string& filePath, int durationSeconds)
    : title(title), artist(artist), filePath(filePath),
      durationSeconds(durationSeconds) {}

// ── Getters ──────────────────────────────────────────────

std::string Song::getTitle() const { return title; }
std::string Song::getArtist() const { return artist; }
std::string Song::getFilePath() const { return filePath; }
int Song::getDurationSeconds() const { return durationSeconds; }

std::string Song::getFormattedDuration() const {
    int minutes = durationSeconds / 60;
    int seconds = durationSeconds % 60;
    std::ostringstream oss;
    oss << std::setw(2) << std::setfill('0') << minutes
        << ":"
        << std::setw(2) << std::setfill('0') << seconds;
    return oss.str();
}

// ── Setters ──────────────────────────────────────────────

void Song::setTitle(const std::string& t) { title = t; }
void Song::setArtist(const std::string& a) { artist = a; }

// ── Operators / Display ──────────────────────────────────

bool Song::operator==(const Song& other) const {
    return filePath == other.filePath;
}

void Song::display() const {
    std::cout << "  Title   : " << title << "\n"
              << "  Artist  : " << artist << "\n"
              << "  Duration: " << getFormattedDuration() << "\n"
              << "  Path    : " << filePath << "\n";
}

// ── Serialization ────────────────────────────────────────

// Format: title|artist|filePath|durationSeconds
std::string Song::serialize() const {
    return title + "|" + artist + "|" + filePath + "|" +
           std::to_string(durationSeconds);
}

Song Song::deserialize(const std::string& line) {
    std::vector<std::string> parts;
    std::stringstream ss(line);
    std::string token;

    while (std::getline(ss, token, '|')) {
        parts.push_back(token);
    }

    if (parts.size() != 4) {
        throw std::runtime_error("Invalid song data: " + line);
    }

    int duration = 0;
    try {
        duration = std::stoi(parts[3]);
    } catch (...) {
        throw std::runtime_error("Invalid duration in song data: " + parts[3]);
    }

    return Song(parts[0], parts[1], parts[2], duration);
}
