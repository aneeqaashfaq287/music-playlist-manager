#pragma once
#include "SongList.h"
#include "CircularSongList.h"
#include "PlaylistSongList.h"
#include "Queue.h"
#include "PriorityQueue.h"
#include "ListeningSession.h"
#include "BinarySearchTree.h"
#include "HashTable.h"

class Playlist {
private:
    SongList songs;                 // Lab 05: singly linked list
    CircularSongList circularSongs; // Lab 06: circular linked list
    PlaylistSongList doublySongs;     // Lab 07: doubly linked list
    Queue normalRequests;            // Lab 03: FIFO queue
    PriorityQueue urgentRequests;    // Lab 04: priority queue
    ListeningSession session;        // Lab 02 stack + playing records
    BinarySearchTree songIndex;      // Lab 08 BST index
    HashTable songHash;              // Lab 09 hash table (Song ID -> record, O(1) average lookup)

public:
    bool addSong(const Song& song);
    bool findSong(int id, Song& result) const;
    bool removeSong(int id);
    bool playSong(int id);
    bool replaySong(int id);
    void addNormalRequest(int id);
    void addPriorityRequest(int id, int priority);
    void processNormalRequest();
    void processPriorityRequest();
    void showAllSongs() const;
    void showCircularSongs() const;
    void rotateCircularSongs();
    void showDoublyForward() const;
    void showDoublyBackward() const;
    void showPlayHistory() const;
    void showPendingPlays() const;
    void undoLastPlay();
    void showBSTInOrder() const;
    void showBSTPreOrder() const;
    void showBSTPostOrder() const;
    void showMinimumSong() const;
    void showMaximumSong() const;
    void showNormalQueue() const;
    void showPriorityQueue() const;
    void sortSongs();
    void reverseSongs();
    void showCollectionStatus() const;
    void showHashTable() const;
    void searchSongHashTrace(int id) const;
    void showHashStatistics() const;
    void loadSampleSongs();
};
