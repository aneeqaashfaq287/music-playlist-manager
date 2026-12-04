#pragma once
#include "node.h"
#include <cstddef>

class SongList {
private:
    Node* head;
    std::size_t count;
public:
    SongList();
    ~SongList();
    SongList(const SongList&) = delete;
    SongList& operator=(const SongList&) = delete;

    bool insertAtHead(const Song& song);
    bool insertAtTail(const Song& song);
    bool insertAtIndex(const Song& song, int index);
    bool removeAtHead();
    bool removeAtIndex(int index);
    bool removeByID(int id);
    bool search(int id, Song& result) const;
    bool updatePlayStatus(int id, bool played);
    void display() const;
    void reverse();
    void sortByID();
    bool swapByID(int firstID, int secondID);
    bool contains(int id) const;
    std::size_t size() const;
    bool empty() const;
    void clear();
};
