#pragma once
#include "Song.h"

struct SessionSongNode {
    Song data;
    SessionSongNode* next;
    explicit SessionSongNode(const Song& song) : data(song), next(nullptr) {}
};
