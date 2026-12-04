# Music Playlist Manager (C++17)

A menu-driven teaching project that mirrors every data-structure concept and major feature represented in the supplied Library Management System Labs 01–09 archive. It is a console simulation: it manages songs and playback state but does not decode or play audio files.

## Project layout

- `include/` — shared `Song` record, node types, and class declarations.
- `src/` — one implementation file per major class, plus menu, input, and `main.cpp`.
- `lab09_PartA/hash_playlist_menu.cpp` — standalone Lab 09 hash-table menu exercise.
- `.vscode/tasks.json` — VS Code build task.

## Build and run in VS Code (Windows with MinGW-w64)

1. Install a C++ compiler such as MinGW-w64 and the C/C++ extension for VS Code.
2. Open the `Music Playlist Manager` folder in VS Code.
3. Open **Terminal → New Terminal** and run:

   ```powershell
   g++ -std=c++17 -Wall -Wextra -Iinclude src/*.cpp -o MusicPlaylistManager.exe
   .\MusicPlaylistManager.exe
   ```

   Or use **Terminal → Run Build Task** (Ctrl+Shift+B), then run the executable from the terminal.

On Linux/macOS, compile with `g++ -std=c++17 -Wall -Wextra -Iinclude src/*.cpp -o MusicPlaylistManager` and run `./MusicPlaylistManager`.

## Features and lab concept mapping

| Reference concept | Playlist version |
| --- | --- |
| Lab 01: C++ fundamentals, structs/classes, objects, pointers, modular files, console input | `Song` records; linked node structs; class-based manager; separate headers/implementations; validated integer input |
| Lab 02: Stack (LIFO) | A linked stack records recently played songs; undo removes the latest play and clears its current-playing flag |
| Lab 03: Queue (FIFO) | A linked queue holds ordinary play requests in arrival order |
| Lab 04: Priority queue | A linked priority queue serves larger numeric priority first; equal priorities remain in arrival order |
| Lab 05: Singly linked list | Main song collection supports insert at head/tail/index, remove at head/index/ID, search, status update, display, sort, reverse, swap, size, and clear |
| Lab 06: Circular linked list | Separate circular song list supports insert, search, remove, display, and rotate the current starting song |
| Lab 07: Doubly linked list | Separate doubly linked song index supports insertion/removal and forward/backward traversal |
| Lab 08: Binary search tree | Song ID index supports insertion, search, removal, in-order/pre-order/post-order traversals, minimum and maximum ID |
| Lab 09: Hash table | Ten buckets with separate chaining and `h(key) = key mod 10`; integrated lookup, status updates, deletion, trace search, statistics, collision reporting, and sample data; standalone menu is included too |

Library-only actions are adapted as follows: borrowing becomes playing a track; undoing a borrow clears the latest play; returning becomes stopping a playing track and adding it to the replay-request queue. The stack, normal queue, priority queue, and replay queue are teaching data structures, so they store song records as requests/history and do not trigger actual sound.

## Sample data / hash collision demo

Choose menu option **32** to add five sample songs (IDs 101, 102, 115, 121, 131). IDs 101, 121, and 131 map to bucket 1, showing separate chaining. Duplicate IDs are rejected.

## Example BST traversal check

Add songs with IDs `50, 30, 70, 20, 40, 60, 80` in that order. The expected ID orders are:

- In-order: `20, 30, 40, 50, 60, 70, 80`
- Pre-order: `50, 30, 20, 40, 70, 60, 80`
- Post-order: `20, 40, 30, 60, 80, 70, 50`

The BST is intentionally an ordinary, non-self-balancing tree, matching the teaching implementation. Sorted insertion can make it skewed.

## Standalone Lab 09 build

From the project folder, run `g++ -std=c++17 -Wall -Wextra lab09_PartA/hash_playlist_menu.cpp -o PlaylistHashDemo.exe`, then `./PlaylistHashDemo.exe` (PowerShell: `.\PlaylistHashDemo.exe`).

