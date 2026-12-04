#pragma once
#include "PlaylistSongNode.h"
#include <cstddef>

class PlaylistSongList {
private:
    PlaylistSongNode* head;
    PlaylistSongNode* tail;
    std::size_t count;
public:
    PlaylistSongList();
    ~PlaylistSongList();
    PlaylistSongList(const PlaylistSongList&) = delete;
    PlaylistSongList& operator=(const PlaylistSongList&) = delete;
    bool append(const Song& song);
    bool removeByID(int id);
    bool search(int id, Song& result) const;
    void displayForward() const;
    void displayBackward() const;
    std::size_t size() const;
    void clear();
};
