#pragma once
#include <vector>
#include <memory>
#include <string>
#include "Song.hpp"

// Playback state
enum class PlaybackState {
    STOPPED,
    PLAYING,
    PAUSED
};

// Controls playback of a queue of songs
// Note: This is a simulated player (no actual audio output) since C++ std has no audio API
class MusicPlayer {
private:
    std::vector<std::shared_ptr<Song>> queue;
    int currentIndex;
    PlaybackState state;
    bool shuffleEnabled;
    bool repeatEnabled;
    std::vector<int> shuffleOrder; // indices for shuffle mode

    void buildShuffleOrder();
    int getNextIndex() const;
    int getPrevIndex() const;

public:
    MusicPlayer();

    // Queue management
    void loadQueue(const std::vector<std::shared_ptr<Song>>& songs);
    void clearQueue();

    // Playback controls
    void play();
    void pause();
    void resume();
    void stop();
    bool next();
    bool previous();

    // Mode toggles
    void toggleShuffle();
    void toggleRepeat();

    // State queries
    PlaybackState getState() const;
    bool isShuffleEnabled() const;
    bool isRepeatEnabled() const;
    std::shared_ptr<Song> getCurrentSong() const;
    int getCurrentIndex() const;
    int getQueueSize() const;
    std::string getStateString() const;

    // Display
    void displayStatus() const;
    void displayQueue() const;
};
