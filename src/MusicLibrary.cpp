#include "MusicLibrary.hpp"
#include <iostream>
#include <algorithm>
#include <stdexcept>

bool MusicLibrary::addSong(const std::string& title, const std::string& artist,
                           const std::string& filePath, int durationSeconds) {
    if (songIndex.count(filePath)) {
        return false; // duplicate
    }
    auto song = std::make_shared<Song>(title, artist, filePath, durationSeconds);
    songs.push_back(song);
    songIndex[filePath] = song;
    return true;
}

bool MusicLibrary::removeSong(const std::string& filePath) {
    auto it = songIndex.find(filePath);
    if (it == songIndex.end()) return false;

    songIndex.erase(it);
    songs.erase(
        std::remove_if(songs.begin(), songs.end(),
            [&](const std::shared_ptr<Song>& s) {
                return s->getFilePath() == filePath;
            }),
        songs.end()
    );
    return true;
}

std::shared_ptr<Song> MusicLibrary::findByPath(const std::string& filePath) const {
    auto it = songIndex.find(filePath);
    return (it != songIndex.end()) ? it->second : nullptr;
}

std::vector<std::shared_ptr<Song>> MusicLibrary::searchByTitle(
    const std::string& query) const
{
    std::vector<std::shared_ptr<Song>> results;
    std::string q = query;
    std::transform(q.begin(), q.end(), q.begin(), ::tolower);

    for (const auto& s : songs) {
        std::string t = s->getTitle();
        std::transform(t.begin(), t.end(), t.begin(), ::tolower);
        if (t.find(q) != std::string::npos) {
            results.push_back(s);
        }
    }
    return results;
}

std::vector<std::shared_ptr<Song>> MusicLibrary::searchByArtist(
    const std::string& query) const
{
    std::vector<std::shared_ptr<Song>> results;
    std::string q = query;
    std::transform(q.begin(), q.end(), q.begin(), ::tolower);

    for (const auto& s : songs) {
        std::string a = s->getArtist();
        std::transform(a.begin(), a.end(), a.begin(), ::tolower);
        if (a.find(q) != std::string::npos) {
            results.push_back(s);
        }
    }
    return results;
}

void MusicLibrary::sortByTitle() {
    std::sort(songs.begin(), songs.end(),
        [](const std::shared_ptr<Song>& a, const std::shared_ptr<Song>& b) {
            std::string ta = a->getTitle(), tb = b->getTitle();
            std::transform(ta.begin(), ta.end(), ta.begin(), ::tolower);
            std::transform(tb.begin(), tb.end(), tb.begin(), ::tolower);
            return ta < tb;
        });
}

void MusicLibrary::sortByArtist() {
    std::sort(songs.begin(), songs.end(),
        [](const std::shared_ptr<Song>& a, const std::shared_ptr<Song>& b) {
            std::string aa = a->getArtist(), ab = b->getArtist();
            std::transform(aa.begin(), aa.end(), aa.begin(), ::tolower);
            std::transform(ab.begin(), ab.end(), ab.begin(), ::tolower);
            return aa < ab;
        });
}

const std::vector<std::shared_ptr<Song>>& MusicLibrary::getSongs() const {
    return songs;
}

int MusicLibrary::getSongCount() const {
    return static_cast<int>(songs.size());
}

bool MusicLibrary::isEmpty() const {
    return songs.empty();
}

void MusicLibrary::displayAll() const {
    if (songs.empty()) {
        std::cout << "  Library is empty.\n";
        return;
    }
    int idx = 1;
    for (const auto& s : songs) {
        std::cout << "  " << idx++ << ". "
                  << s->getTitle() << " - " << s->getArtist()
                  << " [" << s->getFormattedDuration() << "]\n";
    }
}

void MusicLibrary::displaySearchResults(
    const std::vector<std::shared_ptr<Song>>& results) const
{
    if (results.empty()) {
        std::cout << "  No matching songs found.\n";
        return;
    }
    int idx = 1;
    for (const auto& s : results) {
        std::cout << "  " << idx++ << ". "
                  << s->getTitle() << " - " << s->getArtist()
                  << " [" << s->getFormattedDuration() << "]\n";
    }
}
