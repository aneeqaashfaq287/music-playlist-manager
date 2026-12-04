#include "HashTable.h"
#include <iostream>

HashTable::HashTable() : count(0) {
    for (int i = 0; i < TABLE_SIZE; ++i) table[i] = nullptr;
}

HashTable::~HashTable() { Clear(); }

// h(key) = key mod 10 (negative IDs are folded into the 0..9 range).
int HashTable::HashFunction(int key) const {
    return ((key % TABLE_SIZE) + TABLE_SIZE) % TABLE_SIZE;
}

bool HashTable::Insert(const Song& song, bool& collided) {
    collided = false;
    int index = HashFunction(song.songID);

    for (HashNode* cur = table[index]; cur; cur = cur->next)
        if (cur->data.songID == song.songID) return false;   // duplicate ID

    collided = (table[index] != nullptr);                     // index already used
    HashNode* node = new HashNode(song);
    node->next = table[index];                                // insert at chain head
    table[index] = node;
    ++count;
    return true;
}

bool HashTable::Search(int id, Song& result) const {
    for (HashNode* cur = table[HashFunction(id)]; cur; cur = cur->next)
        if (cur->data.songID == id) { result = cur->data; return true; }
    return false;
}

bool HashTable::SearchWithTrace(int id) const {
    int index = HashFunction(id);
    std::cout << "Hash calculation: " << id << " % " << TABLE_SIZE << " = " << index << '\n';
    HashNode* cur = table[index];
    if (!cur) {
        std::cout << "Index " << index << " is empty -> song not found.\n";
        return false;
    }
    int steps = 0;
    while (cur) {
        ++steps;
        std::cout << "  Comparison " << steps << ": chain has ID " << cur->data.songID;
        if (cur->data.songID == id) {
            std::cout << "  -> MATCH\n";
            std::cout << "Song Found at index " << index << " after " << steps
                      << " comparison(s):\n" << cur->data << '\n';
            return true;
        }
        std::cout << "  -> no match\n";
        cur = cur->next;
    }
    std::cout << "End of chain reached after " << steps << " comparison(s) -> song not found.\n";
    return false;
}

bool HashTable::Remove(int id) {
    int index = HashFunction(id);
    HashNode* cur = table[index];
    HashNode* prev = nullptr;
    while (cur) {
        if (cur->data.songID == id) {
            if (!prev) table[index] = cur->next;   // first node of the chain
            else prev->next = cur->next;           // bypass middle/last node
            delete cur;
            --count;
            return true;
        }
        prev = cur;
        cur = cur->next;
    }
    return false;
}

bool HashTable::UpdatePlayStatus(int id, bool played) {
    for (HashNode* cur = table[HashFunction(id)]; cur; cur = cur->next)
        if (cur->data.songID == id) { cur->data.isPlaying = played; return true; }
    return false;
}

bool HashTable::Contains(int id) const {
    Song tmp;
    return Search(id, tmp);
}

void HashTable::Display() const {
    for (int i = 0; i < TABLE_SIZE; ++i) {
        std::cout << "Index " << i << ": ";
        for (HashNode* cur = table[i]; cur; cur = cur->next)
            std::cout << "[" << cur->data.songID << ", " << cur->data.title << "] -> ";
        std::cout << "NULL\n";
    }
}

void HashTable::ShowStatistics() const {
    int used = 0, longest = 0, collisions = 0;
    for (int i = 0; i < TABLE_SIZE; ++i) {
        int len = 0;
        for (HashNode* cur = table[i]; cur; cur = cur->next) ++len;
        if (len > 0) ++used;
        if (len > 1) collisions += len - 1;
        if (len > longest) longest = len;
    }
    std::cout << "Table size           : " << TABLE_SIZE << '\n'
              << "Songs stored         : " << count << '\n'
              << "Indexes in use       : " << used << " / " << TABLE_SIZE << '\n'
              << "Collisions (extra)   : " << collisions << '\n'
              << "Longest chain        : " << longest << '\n'
              << "Load factor (n/size) : " << static_cast<double>(count) / TABLE_SIZE << '\n';
}

void HashTable::Clear() {
    for (int i = 0; i < TABLE_SIZE; ++i) {
        HashNode* cur = table[i];
        while (cur) { HashNode* tmp = cur; cur = cur->next; delete tmp; }
        table[i] = nullptr;
    }
    count = 0;
}

std::size_t HashTable::Size() const { return count; }
