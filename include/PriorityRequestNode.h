#pragma once
#include "Song.h"

struct PriorityRequestNode {
    Song data;
    int priority;
    PriorityRequestNode* next;
    PriorityRequestNode(const Song& song, int p) : data(song), priority(p), next(nullptr) {}
};
