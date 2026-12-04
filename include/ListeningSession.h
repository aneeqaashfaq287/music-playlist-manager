#pragma once
#include "Stack.h"
#include "Queue.h"

class ListeningSession {
private:
    Stack playedSongs;
    Queue pendingPlays;
public:
    void recordPlay(const Song& song);
    bool undoLastPlay(Song& song);
    void addReplayRequest(const Song& song);
    bool processReplay(Song& song);
    void showPlayHistory() const;
    void showPendingPlays() const;
};
