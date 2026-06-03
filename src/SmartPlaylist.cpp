#include "SmartPlaylist.hpp"
#include <iostream>
#include <sstream>
#include <algorithm>
#include <stdexcept>

SmartPlaylist::SmartPlaylist(const std::string& name, SmartRule rule,
                             const std::string& keyword)
    : Playlist(name), rule(rule), keyword(keyword) {}

void SmartPlaylist::refresh(const std::vector<std::shared_ptr<Song>>& allSongs) {
    songs.clear();
    std::string kw = keyword;
    // case-insensitive: convert both to lower
    std::transform(kw.begin(), kw.end(), kw.begin(), ::tolower);

    for (const auto& song : allSongs) {
        std::string field = (rule == SmartRule::TITLE_CONTAINS)
                            ? song->getTitle()
                            : song->getArtist();
        std::transform(field.begin(), field.end(), field.begin(), ::tolower);

        if (field.find(kw) != std::string::npos) {
            songs.push_back(song);
        }
    }
}

SmartRule SmartPlaylist::getRule() const { return rule; }
std::string SmartPlaylist::getKeyword() const { return keyword; }

std::string SmartPlaylist::getRuleString() const {
    return (rule == SmartRule::TITLE_CONTAINS) ? "title" : "artist";
}

std::string SmartPlaylist::getType() const {
    return "smart";
}

void SmartPlaylist::display() const {
    std::cout << "[Smart Playlist] " << name
              << " | Rule: " << getRuleString()
              << " contains \"" << keyword << "\""
              << " (" << songs.size() << " songs)\n";
    displaySongs();
}

// Serialization format:
// SMART|name|ruleType|keyword
std::string SmartPlaylist::serialize() const {
    return "SMART|" + name + "|" + getRuleString() + "|" + keyword;
}

std::unique_ptr<SmartPlaylist> SmartPlaylist::deserialize(const std::string& line) {
    std::vector<std::string> parts;
    std::stringstream ss(line);
    std::string token;

    while (std::getline(ss, token, '|')) {
        parts.push_back(token);
    }

    if (parts.size() != 4 || parts[0] != "SMART") {
        throw std::runtime_error("Invalid SmartPlaylist data: " + line);
    }

    SmartRule rule;
    if (parts[2] == "title") {
        rule = SmartRule::TITLE_CONTAINS;
    } else if (parts[2] == "artist") {
        rule = SmartRule::ARTIST_CONTAINS;
    } else {
        throw std::runtime_error("Unknown smart playlist rule: " + parts[2]);
    }

    return std::make_unique<SmartPlaylist>(parts[1], rule, parts[3]);
}
