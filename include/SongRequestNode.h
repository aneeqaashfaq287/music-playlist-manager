#pragma once
#include "Song.h"

struct SongRequestNode {
    Song data;
    SongRequestNode* next;
    explicit SongRequestNode(const Song& song) : data(song), next(nullptr) {}
};
