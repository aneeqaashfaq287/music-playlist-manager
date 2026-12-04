#include "ListeningSession.h"
#include <iostream>
void ListeningSession::recordPlay(const Song& b){playedSongs.push(b);}
bool ListeningSession::undoLastPlay(Song& b){return playedSongs.pop(b);}
void ListeningSession::addReplayRequest(const Song& b){pendingPlays.enqueue(b);}
bool ListeningSession::processReplay(Song& b){return pendingPlays.dequeue(b);}
void ListeningSession::showPlayHistory() const{std::cout<<"Play history (latest first):\n";playedSongs.display();}
void ListeningSession::showPendingPlays() const{std::cout<<"Pending replay queue:\n";pendingPlays.display();}

