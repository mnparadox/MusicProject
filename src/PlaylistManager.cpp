#include "PlaylistManager.hpp"
#include <iostream>
#include <algorithm>

bool PlaylistManager::createManualPlaylist(const std::string& name) {
    if (findPlaylist(name)) return false; // name already exists
    playlists.push_back(std::make_unique<ManualPlaylist>(name));
    return true;
}

bool PlaylistManager::createSmartPlaylist(const std::string& name, SmartRule rule,
                                          const std::string& keyword,
                                          const std::vector<std::shared_ptr<Song>>& allSongs)
{
    if (findPlaylist(name)) return false;
    auto sp = std::make_unique<SmartPlaylist>(name, rule, keyword);
    sp->refresh(allSongs);
    playlists.push_back(std::move(sp));
    return true;
}

bool PlaylistManager::deletePlaylist(const std::string& name) {
    auto it = std::remove_if(playlists.begin(), playlists.end(),
        [&](const std::unique_ptr<Playlist>& p) {
            return p->getName() == name;
        });
    if (it == playlists.end()) return false;
    playlists.erase(it, playlists.end());
    return true;
}

bool PlaylistManager::addSongToPlaylist(const std::string& playlistName,
                                        std::shared_ptr<Song> song) {
    Playlist* pl = findPlaylist(playlistName);
    if (!pl) return false;

    // Only manual playlists allow direct song addition
    ManualPlaylist* mp = dynamic_cast<ManualPlaylist*>(pl);
    if (!mp) return false;

    mp->addSong(song);
    return true;
}

bool PlaylistManager::removeSongFromPlaylist(const std::string& playlistName,
                                             const std::string& filePath) {
    Playlist* pl = findPlaylist(playlistName);
    if (!pl) return false;

    ManualPlaylist* mp = dynamic_cast<ManualPlaylist*>(pl);
    if (!mp) return false;

    mp->removeSong(filePath);
    return true;
}

void PlaylistManager::removeSongFromAll(const std::string& filePath) {
    for (auto& pl : playlists) {
        ManualPlaylist* mp = dynamic_cast<ManualPlaylist*>(pl.get());
        if (mp) mp->removeSong(filePath);
    }
}

void PlaylistManager::refreshSmartPlaylists(
    const std::vector<std::shared_ptr<Song>>& allSongs)
{
    for (auto& pl : playlists) {
        SmartPlaylist* sp = dynamic_cast<SmartPlaylist*>(pl.get());
        if (sp) sp->refresh(allSongs);
    }
}

Playlist* PlaylistManager::findPlaylist(const std::string& name) const {
    for (const auto& p : playlists) {
        if (p->getName() == name) return p.get();
    }
    return nullptr;
}

const std::vector<std::unique_ptr<Playlist>>& PlaylistManager::getPlaylists() const {
    return playlists;
}

int PlaylistManager::getPlaylistCount() const {
    return static_cast<int>(playlists.size());
}

void PlaylistManager::displayAll() const {
    if (playlists.empty()) {
        std::cout << "  No playlists.\n";
        return;
    }
    int idx = 1;
    for (const auto& p : playlists) {
        std::cout << "  " << idx++ << ". [" << p->getType() << "] "
                  << p->getName() << " (" << p->getSongCount() << " songs)\n";
    }
}
