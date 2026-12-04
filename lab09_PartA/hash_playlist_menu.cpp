// Lab 09 - Part A: Menu-driven Playlist Song Record Lookup using a Hash Table
// Hash function : h(key) = key mod 10
// Collisions    : separate chaining (singly linked list)
// Build         : g++ -std=c++17 -Wall -Wextra lab09_PartA/hash_playlist_menu.cpp -o partA
#include <iostream>
#include <limits>
#include <string>
using namespace std;

const int TABLE_SIZE = 10;

struct SongNode {
    int songID;
    string title;
    SongNode* next;
    SongNode(int id, const string& name) : songID(id), title(name), next(nullptr) {}
};

class HashTable {
private:
    SongNode* table[TABLE_SIZE];

    int HashFunction(int key) const { return ((key % TABLE_SIZE) + TABLE_SIZE) % TABLE_SIZE; }

public:
    HashTable() { for (int i = 0; i < TABLE_SIZE; i++) table[i] = nullptr; }

    void Insert(int id, const string& title) {
        int index = HashFunction(id);
        for (SongNode* cur = table[index]; cur; cur = cur->next) {
            if (cur->songID == id) { cout << "Song ID already exists.\n"; return; }
        }
        bool collision = (table[index] != nullptr);
        SongNode* newNode = new SongNode(id, title);
        newNode->next = table[index];
        table[index] = newNode;
        cout << "Song inserted successfully at index " << index << ".\n";
        if (collision) cout << "Collision handled: song chained at index " << index << ".\n";
    }

    void Search(int id) const {
        int index = HashFunction(id);
        cout << "Hash calculation: " << id << " % " << TABLE_SIZE << " = " << index << '\n';
        for (SongNode* cur = table[index]; cur; cur = cur->next) {
            if (cur->songID == id) {
                cout << "Song Found!\nSong ID: " << cur->songID << "\nTitle: " << cur->title << '\n';
                return;
            }
        }
        cout << (table[index] ? "Song not found in the chain.\n" : "Index is empty. Song not found.\n");
    }

    void Remove(int id) {
        int index = HashFunction(id);
        SongNode* cur = table[index];
        SongNode* prev = nullptr;
        while (cur) {
            if (cur->songID == id) {
                if (!prev) table[index] = cur->next; else prev->next = cur->next;
                delete cur;
                cout << "Song deleted successfully.\n";
                return;
            }
            prev = cur;
            cur = cur->next;
        }
        cout << "Song not found.\n";
    }

    void Display() const {
        for (int i = 0; i < TABLE_SIZE; i++) {
            cout << "Index " << i << ": ";
            for (SongNode* cur = table[i]; cur; cur = cur->next)
                cout << "[" << cur->songID << ", " << cur->title << "] -> ";
            cout << "NULL\n";
        }
    }

    ~HashTable() {
        for (int i = 0; i < TABLE_SIZE; i++) {
            SongNode* cur = table[i];
            while (cur) { SongNode* tmp = cur; cur = cur->next; delete tmp; }
        }
    }
};

int ReadInt(const char* prompt) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value) { cin.ignore(numeric_limits<streamsize>::max(), '\n'); return value; }
        cout << "Invalid input. Please enter a number.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

int main() {
    HashTable playlist;
    int choice;
    do {
        cout << "\n===== PLAYLIST HASH TABLE MENU =====\n"
             << "1. Insert Song\n2. Search Song\n3. Delete Song\n4. Display Hash Table\n0. Exit\n";
        choice = ReadInt("Enter choice: ");
        switch (choice) {
            case 1: {
                int id = ReadInt("Enter Song ID: ");
                string title;
                cout << "Enter Title: ";
                getline(cin, title);
                playlist.Insert(id, title);
                break;
            }
            case 2: playlist.Search(ReadInt("Enter Song ID to search: ")); break;
            case 3: playlist.Remove(ReadInt("Enter Song ID to delete: ")); break;
            case 4: playlist.Display(); break;
            case 0: cout << "Exiting. All memory released.\n"; break;
            default: cout << "Invalid choice. Try again.\n";
        }
    } while (choice != 0);
    return 0;
}

