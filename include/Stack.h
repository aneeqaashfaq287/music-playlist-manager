#pragma once
#include "SessionSongNode.h"
#include <cstddef>

class Stack {
private:
    SessionSongNode* topNode;
    std::size_t count;
public:
    Stack();
    ~Stack();
    Stack(const Stack&) = delete;
    Stack& operator=(const Stack&) = delete;
    void push(const Song& song);
    bool pop(Song& result);
    bool peek(Song& result) const;
    bool isEmpty() const;
    std::size_t size() const;
    void display() const;
    void clear();
};
