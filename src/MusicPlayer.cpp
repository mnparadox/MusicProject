#include "MusicPlayer.hpp"
#include <iostream>
#include <algorithm>
#include <numeric>
#include <random>
#include <stdexcept>

MusicPlayer::MusicPlayer()
    : currentIndex(-1), state(PlaybackState::STOPPED),
      shuffleEnabled(false), repeatEnabled(false) {}

void MusicPlayer::loadQueue(const std::vector<std::shared_ptr<Song>>& songs) {
    queue = songs;
    currentIndex = queue.empty() ? -1 : 0;
    state = PlaybackState::STOPPED;
    if (shuffleEnabled) buildShuffleOrder();
}

void MusicPlayer::clearQueue() {
    queue.clear();
    shuffleOrder.clear();
    currentIndex = -1;
    state = PlaybackState::STOPPED;
}

void MusicPlayer::buildShuffleOrder() {
    shuffleOrder.resize(queue.size());
    std::iota(shuffleOrder.begin(), shuffleOrder.end(), 0);
    std::random_device rd;
    std::mt19937 g(rd());
    std::shuffle(shuffleOrder.begin(), shuffleOrder.end(), g);

    // Ensure current song stays at front
    if (currentIndex >= 0 && currentIndex < static_cast<int>(queue.size())) {
        auto it = std::find(shuffleOrder.begin(), shuffleOrder.end(), currentIndex);
        if (it != shuffleOrder.end()) std::iter_swap(shuffleOrder.begin(), it);
    }
}

int MusicPlayer::getNextIndex() const {
    if (queue.empty()) return -1;
    int size = static_cast<int>(queue.size());

    if (shuffleEnabled) {
        // Find current position in shuffle order
        for (int i = 0; i < static_cast<int>(shuffleOrder.size()); ++i) {
            if (shuffleOrder[i] == currentIndex) {
                int nextPos = i + 1;
                if (nextPos >= size) return repeatEnabled ? shuffleOrder[0] : -1;
                return shuffleOrder[nextPos];
            }
        }
        return -1;
    }

    int next = currentIndex + 1;
    if (next >= size) return repeatEnabled ? 0 : -1;
    return next;
}

int MusicPlayer::getPrevIndex() const {
    if (queue.empty()) return -1;
    int size = static_cast<int>(queue.size());

    if (shuffleEnabled) {
        for (int i = 0; i < static_cast<int>(shuffleOrder.size()); ++i) {
            if (shuffleOrder[i] == currentIndex) {
                int prevPos = i - 1;
                if (prevPos < 0) return repeatEnabled ? shuffleOrder[size - 1] : -1;
                return shuffleOrder[prevPos];
            }
        }
        return -1;
    }

    int prev = currentIndex - 1;
    if (prev < 0) return repeatEnabled ? size - 1 : -1;
    return prev;
}

void MusicPlayer::play() {
    if (queue.empty()) {
        std::cout << "  Queue is empty. Add songs first.\n";
        return;
    }
    if (currentIndex < 0) currentIndex = 0;
    state = PlaybackState::PLAYING;
    std::cout << "  >> Playing: " << queue[currentIndex]->getTitle()
              << " - " << queue[currentIndex]->getArtist() << "\n";
}

void MusicPlayer::pause() {
    if (state != PlaybackState::PLAYING) {
        std::cout << "  Nothing is playing.\n";
        return;
    }
    state = PlaybackState::PAUSED;
    std::cout << "  || Paused: " << queue[currentIndex]->getTitle() << "\n";
}

void MusicPlayer::resume() {
    if (state != PlaybackState::PAUSED) {
        std::cout << "  Nothing is paused.\n";
        return;
    }
    state = PlaybackState::PLAYING;
    std::cout << "  >> Resumed: " << queue[currentIndex]->getTitle() << "\n";
}

void MusicPlayer::stop() {
    state = PlaybackState::STOPPED;
    std::cout << "  [] Stopped.\n";
}

bool MusicPlayer::next() {
    int idx = getNextIndex();
    if (idx == -1) {
        std::cout << "  End of queue.\n";
        state = PlaybackState::STOPPED;
        return false;
    }
    currentIndex = idx;
    if (state == PlaybackState::PLAYING) {
        std::cout << "  >> Next: " << queue[currentIndex]->getTitle()
                  << " - " << queue[currentIndex]->getArtist() << "\n";
    }
    return true;
}

bool MusicPlayer::previous() {
    int idx = getPrevIndex();
    if (idx == -1) {
        std::cout << "  Already at the beginning.\n";
        return false;
    }
    currentIndex = idx;
    if (state == PlaybackState::PLAYING) {
        std::cout << "  >> Previous: " << queue[currentIndex]->getTitle()
                  << " - " << queue[currentIndex]->getArtist() << "\n";
    }
    return true;
}

void MusicPlayer::toggleShuffle() {
    shuffleEnabled = !shuffleEnabled;
    if (shuffleEnabled && !queue.empty()) buildShuffleOrder();
    std::cout << "  Shuffle: " << (shuffleEnabled ? "ON" : "OFF") << "\n";
}

void MusicPlayer::toggleRepeat() {
    repeatEnabled = !repeatEnabled;
    std::cout << "  Repeat: " << (repeatEnabled ? "ON" : "OFF") << "\n";
}

PlaybackState MusicPlayer::getState() const { return state; }
bool MusicPlayer::isShuffleEnabled() const { return shuffleEnabled; }
bool MusicPlayer::isRepeatEnabled() const { return repeatEnabled; }

std::shared_ptr<Song> MusicPlayer::getCurrentSong() const {
    if (currentIndex < 0 || currentIndex >= static_cast<int>(queue.size()))
        return nullptr;
    return queue[currentIndex];
}

int MusicPlayer::getCurrentIndex() const { return currentIndex; }
int MusicPlayer::getQueueSize() const { return static_cast<int>(queue.size()); }

std::string MusicPlayer::getStateString() const {
    switch (state) {
        case PlaybackState::PLAYING: return "Playing";
        case PlaybackState::PAUSED:  return "Paused";
        default:                     return "Stopped";
    }
}

void MusicPlayer::displayStatus() const {
    std::cout << "  State   : " << getStateString() << "\n";
    std::cout << "  Shuffle : " << (shuffleEnabled ? "ON" : "OFF") << "\n";
    std::cout << "  Repeat  : " << (repeatEnabled ? "ON" : "OFF") << "\n";
    auto current = getCurrentSong();
    if (current) {
        std::cout << "  Current : " << current->getTitle()
                  << " - " << current->getArtist() << "\n";
    } else {
        std::cout << "  Current : (none)\n";
    }
    std::cout << "  Queue   : " << queue.size() << " songs\n";
}

void MusicPlayer::displayQueue() const {
    if (queue.empty()) {
        std::cout << "  Queue is empty.\n";
        return;
    }
    int idx = 1;
    for (int i = 0; i < static_cast<int>(queue.size()); ++i) {
        std::cout << "  " << (i == currentIndex ? "> " : "  ")
                  << idx++ << ". "
                  << queue[i]->getTitle() << " - " << queue[i]->getArtist()
                  << " [" << queue[i]->getFormattedDuration() << "]\n";
    }
}
