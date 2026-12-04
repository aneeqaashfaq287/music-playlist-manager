#pragma once
#include "CircularSongNode.h"
#include <cstddef>

class CircularSongList {
private:
    CircularSongNode* tail;
    std::size_t count;
public:
    CircularSongList();
    ~CircularSongList();
    CircularSongList(const CircularSongList&) = delete;
    CircularSongList& operator=(const CircularSongList&) = delete;
    bool insert(const Song& song);
    bool removeByID(int id);
    bool search(int id, Song& result) const;
    void display() const;
    void rotate();
    std::size_t size() const;
    void clear();
};
