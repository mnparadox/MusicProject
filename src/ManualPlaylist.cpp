#include "ManualPlaylist.hpp"
#include <iostream>
#include <sstream>
#include <stdexcept>

ManualPlaylist::ManualPlaylist(const std::string& name) : Playlist(name) {}

void ManualPlaylist::addSong(std::shared_ptr<Song> song) {
    if (!containsSong(song->getFilePath())) {
        songs.push_back(song);
    }
}

void ManualPlaylist::removeSong(const std::string& filePath) {
    removeSongByPath(filePath);
}

std::string ManualPlaylist::getType() const {
    return "manual";
}

void ManualPlaylist::display() const {
    std::cout << "[Manual Playlist] " << name
              << " (" << songs.size() << " songs)\n";
    displaySongs();
}

// Serialization format:
// MANUAL|name|path1;path2;path3
std::string ManualPlaylist::serialize() const {
    std::string result = "MANUAL|" + name + "|";
    for (size_t i = 0; i < songs.size(); ++i) {
        result += songs[i]->getFilePath();
        if (i + 1 < songs.size()) result += ";";
    }
    return result;
}

std::unique_ptr<ManualPlaylist> ManualPlaylist::deserialize(
    const std::string& line,
    const std::vector<std::shared_ptr<Song>>& allSongs)
{
    std::vector<std::string> parts;
    std::stringstream ss(line);
    std::string token;

    while (std::getline(ss, token, '|')) {
        parts.push_back(token);
    }

    if (parts.size() < 2 || parts[0] != "MANUAL") {
        throw std::runtime_error("Invalid ManualPlaylist data: " + line);
    }

    auto playlist = std::make_unique<ManualPlaylist>(parts[1]);

    if (parts.size() >= 3 && !parts[2].empty()) {
        std::stringstream pathStream(parts[2]);
        std::string path;
        while (std::getline(pathStream, path, ';')) {
            for (const auto& song : allSongs) {
                if (song->getFilePath() == path) {
                    playlist->addSong(song);
                    break;
                }
            }
        }
    }

    return playlist;
}
