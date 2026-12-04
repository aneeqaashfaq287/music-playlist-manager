#pragma once
#include "Song.h"

struct Node {
    Song data;
    Node* next;
    explicit Node(const Song& song) : data(song), next(nullptr) {}
};
