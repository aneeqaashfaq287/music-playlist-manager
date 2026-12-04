#pragma once
#include "Song.h"

struct PlaylistSongNode {
    Song data;
    PlaylistSongNode* prev;
    PlaylistSongNode* next;
    explicit PlaylistSongNode(const Song& song) : data(song), prev(nullptr), next(nullptr) {}
};
