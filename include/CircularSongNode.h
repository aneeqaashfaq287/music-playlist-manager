#pragma once
#include "Song.h"

struct CircularSongNode {
    Song data;
    CircularSongNode* next;
    explicit CircularSongNode(const Song& song) : data(song), next(nullptr) {}
};
