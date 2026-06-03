#include "Playlist.hpp"
#include <iostream>
#include <algorithm>

Playlist::Playlist(const std::string& name) : name(name) {}

std::string Playlist::getName() const { return name; }

const std::vector<std::shared_ptr<Song>>& Playlist::getSongs() const {
    return songs;
}

int Playlist::getSongCount() const {
    return static_cast<int>(songs.size());
}

bool Playlist::containsSong(const std::string& filePath) const {
    for (const auto& s : songs) {
        if (s->getFilePath() == filePath) return true;
    }
    return false;
}

void Playlist::removeSongByPath(const std::string& filePath) {
    songs.erase(
        std::remove_if(songs.begin(), songs.end(),
            [&](const std::shared_ptr<Song>& s) {
                return s->getFilePath() == filePath;
            }),
        songs.end()
    );
}

void Playlist::displaySongs() const {
    if (songs.empty()) {
        std::cout << "  (no songs)\n";
        return;
    }
    int idx = 1;
    for (const auto& s : songs) {
        std::cout << "  " << idx++ << ". "
                  << s->getTitle() << " - " << s->getArtist()
                  << " [" << s->getFormattedDuration() << "]\n";
    }
}
