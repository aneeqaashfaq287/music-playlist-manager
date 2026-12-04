#pragma once
#include "SongRequestNode.h"
#include <cstddef>

class Queue {
private:
    SongRequestNode* frontNode;
    SongRequestNode* rearNode;
    std::size_t count;
public:
    Queue();
    ~Queue();
    Queue(const Queue&) = delete;
    Queue& operator=(const Queue&) = delete;
    void enqueue(const Song& song);
    bool dequeue(Song& result);
    bool peek(Song& result) const;
    bool isEmpty() const;
    std::size_t size() const;
    void display() const;
    void clear();
};
