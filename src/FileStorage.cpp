#include "FileStorage.hpp"
#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <sys/stat.h>

FileStorage::FileStorage(const std::string& songsFile,
                         const std::string& playlistsFile)
    : songsFilePath(songsFile), playlistsFilePath(playlistsFile) {}

// Create directory if it doesn't exist (POSIX)
void FileStorage::ensureDirectoryExists(const std::string& path) const {
    // Extract directory portion
    size_t pos = path.rfind('/');
    if (pos == std::string::npos) return;
    std::string dir = path.substr(0, pos);
    // mkdir ignores if already exists
    mkdir(dir.c_str(), 0755);
}

void FileStorage::saveSongs(
    const std::vector<std::shared_ptr<Song>>& songs) const
{
    try {
        ensureDirectoryExists(songsFilePath);
        std::ofstream file(songsFilePath);

        if (!file.is_open()) {
            throw std::runtime_error("Cannot open file for writing: " + songsFilePath);
        }

        for (const auto& song : songs) {
            file << song->serialize() << "\n";
        }

        file.close();
    } catch (const std::exception& e) {
        std::cerr << "  [ERROR] Failed to save songs: " << e.what() << "\n";
    }
}

void FileStorage::savePlaylists(
    const std::vector<std::unique_ptr<Playlist>>& playlists) const
{
    try {
        ensureDirectoryExists(playlistsFilePath);
        std::ofstream file(playlistsFilePath);

        if (!file.is_open()) {
            throw std::runtime_error("Cannot open file for writing: " + playlistsFilePath);
        }

        for (const auto& playlist : playlists) {
            file << playlist->serialize() << "\n";
        }

        file.close();
    } catch (const std::exception& e) {
        std::cerr << "  [ERROR] Failed to save playlists: " << e.what() << "\n";
    }
}

std::vector<std::shared_ptr<Song>> FileStorage::loadSongs() const {
    std::vector<std::shared_ptr<Song>> songs;
    std::ifstream file(songsFilePath);

    if (!file.is_open()) {
        // File doesn't exist yet — not an error on first run
        return songs;
    }

    std::string line;
    int lineNum = 0;
    while (std::getline(file, line)) {
        ++lineNum;
        if (line.empty()) continue;
        try {
            Song s = Song::deserialize(line);
            songs.push_back(std::make_shared<Song>(s));
        } catch (const std::exception& e) {
            std::cerr << "  [WARNING] Skipping invalid song at line "
                      << lineNum << ": " << e.what() << "\n";
        }
    }

    return songs;
}

void FileStorage::loadPlaylists(
    PlaylistManager& manager,
    const std::vector<std::shared_ptr<Song>>& allSongs) const
{
    std::ifstream file(playlistsFilePath);
    if (!file.is_open()) return;

    std::string line;
    int lineNum = 0;
    while (std::getline(file, line)) {
        ++lineNum;
        if (line.empty()) continue;

        try {
            if (line.substr(0, 7) == "MANUAL|") {
                auto pl = ManualPlaylist::deserialize(line, allSongs);
                // Re-insert via PlaylistManager (bypass name-collision check)
                manager.createManualPlaylist(pl->getName());
                for (const auto& song : pl->getSongs()) {
                    manager.addSongToPlaylist(pl->getName(), song);
                }
            } else if (line.substr(0, 6) == "SMART|") {
                auto pl = SmartPlaylist::deserialize(line);
                manager.createSmartPlaylist(pl->getName(), pl->getRule(),
                                            pl->getKeyword(), allSongs);
            } else {
                std::cerr << "  [WARNING] Unknown playlist type at line "
                          << lineNum << ": " << line << "\n";
            }
        } catch (const std::exception& e) {
            std::cerr << "  [WARNING] Skipping invalid playlist at line "
                      << lineNum << ": " << e.what() << "\n";
        }
    }
}

std::string FileStorage::getSongsFilePath() const    { return songsFilePath; }
std::string FileStorage::getPlaylistsFilePath() const { return playlistsFilePath; }
