#pragma once
#include <string>
#include <iostream>

struct Song {
    int songID{};
    std::string title;
    std::string artist;
    bool isPlaying{false};

    Song() = default;
    Song(int id, const std::string& t, const std::string& a)
        : songID(id), title(t), artist(a), isPlaying(false) {}
};

inline std::ostream& operator<<(std::ostream& out, const Song& song) {
    out << "ID: " << song.songID << " | Title: " << song.title
        << " | Artist: " << song.artist
        << " | Status: " << (song.isPlaying ? "Playing" : "Available");
    return out;
}
