
#include "Menu.h"
#include "Input.h"
#include <iostream>
#include <iomanip>

using namespace std;

void runMenu()
{
    Playlist playlist;
    bool running = true;

    while (running)
    {
        cout << "\n";
        cout << "====================================================\n";
        cout << "             MUSIC PLAYLIST MANAGER              \n";
        cout << "====================================================\n";
       
        cout << "\n--------------- SONG MANAGEMENT -------------------\n";
        cout << "  1.  Add New Song\n";
        cout << "  2.  Search Song by ID\n";
        cout << "  3.  Remove Song\n";
        cout << "  4.  Display All Songs\n";
        cout << "  5.  Sort Songs by ID\n";
        cout << "  6.  Reverse Song List\n";
        cout << "  7.  Show Collection Status\n";

        cout << "\n--------------- STACK (LAB 02) --------------------\n";
        cout << "  8.  Play a Song (Push)\n";
        cout << "  9.  Undo Last Play (Pop)\n";
        cout << "  10. Display Play History\n";

        cout << "\n--------------- QUEUE (LAB 03) --------------------\n";
        cout << "  11. Add Normal Song Request\n";
        cout << "  12. Process Normal Request\n";
        cout << "  13. Display Normal Queue\n";

        cout << "\n------------ PRIORITY QUEUE (LAB 04) --------------\n";
        cout << "  14. Add Priority Request\n";
        cout << "  15. Process Priority Request\n";
        cout << "  16. Display Priority Queue\n";

        cout << "\n------- CIRCULAR LINKED LIST (LAB 06) --------------\n";
        cout << "  17. Display Circular Linked List\n";
        cout << "  18. Rotate Circular Linked List\n";

        cout << "\n-------- DOUBLY LINKED LIST (LAB 07) ---------------\n";
        cout << "  19. Display Forward\n";
        cout << "  20. Display Backward\n";

        cout << "\n------- BINARY SEARCH TREE (LAB 08) ----------------\n";
        cout << "  21. Inorder Traversal\n";
        cout << "  22. Preorder Traversal\n";
        cout << "  23. Postorder Traversal\n";
        cout << "  24. Find Minimum Song ID\n";
        cout << "  25. Find Maximum Song ID\n";

        cout << "\n--------------- OTHER OPERATIONS -------------------\n";
        cout << "  26. Play a Song\n";
        cout << "  27. Stop Song and Queue Replay\n";
        cout << "  28. Show Pending Replays\n";

        cout << "\n---------- HASH TABLE (LAB 09) ----------------------\n";
        cout << "  29. Display Hash Table (all indexes + chains)\n";
        cout << "  30. Search Song via Hash Table (with trace)\n";
        cout << "  31. Show Hash Table Statistics\n";
        cout << "  32. Load Sample Songs (collision demo)\n";

        cout << "\n====================================================\n";
        cout << "  0.  EXIT PROGRAM\n";
        cout << "====================================================\n";

        int choice = readInt("\nEnter your choice: ");

        int id, priority;
        Song b;

        switch (choice)
        {
            case 1:
                b = readSong();
                playlist.addSong(b);
                break;

            case 2:
                id = readInt("Enter Song ID: ");
                if (playlist.findSong(id, b))
                    cout << b << '\n';
                else
                    cout << "Song not found.\n";
                break;

            case 3:
                id = readInt("Enter Song ID to remove: ");
                playlist.removeSong(id);
                break;

            case 4:
                playlist.showAllSongs();
                break;

            case 5:
                playlist.sortSongs();
                break;

            case 6:
                playlist.reverseSongs();
                break;

            case 7:
                playlist.showCollectionStatus();
                break;

            case 8:
            case 26:
                id = readInt("Enter Song ID to play: ");
                playlist.playSong(id);
                break;

            case 9:
                playlist.undoLastPlay();
                break;

            case 10:
                playlist.showPlayHistory();
                break;

            case 11:
                id = readInt("Enter Song ID: ");
                playlist.addNormalRequest(id);
                break;

            case 12:
                playlist.processNormalRequest();
                break;

            case 13:
                playlist.showNormalQueue();
                break;

            case 14:
                id = readInt("Enter Song ID: ");
                priority = readInt("Enter Priority: ");
                playlist.addPriorityRequest(id, priority);
                break;

            case 15:
                playlist.processPriorityRequest();
                break;

            case 16:
                playlist.showPriorityQueue();
                break;

            case 17:
                playlist.showCircularSongs();
                break;

            case 18:
                playlist.rotateCircularSongs();
                break;

            case 19:
                playlist.showDoublyForward();
                break;

            case 20:
                playlist.showDoublyBackward();
                break;

            case 21:
                playlist.showBSTInOrder();
                break;

            case 22:
                playlist.showBSTPreOrder();
                break;

            case 23:
                playlist.showBSTPostOrder();
                break;

            case 24:
                playlist.showMinimumSong();
                break;

            case 25:
                playlist.showMaximumSong();
                break;

            case 27:
                id = readInt("Enter Song ID to stop and queue for replay: ");
                playlist.replaySong(id);
                break;

            case 28:
                playlist.showPendingPlays();
                break;

            case 29:
                playlist.showHashTable();
                break;

            case 30:
                id = readInt("Enter Song ID to search: ");
                playlist.searchSongHashTrace(id);
                break;

            case 31:
                playlist.showHashStatistics();
                break;

            case 32:
                playlist.loadSampleSongs();
                break;

            case 0:
                cout << "\n====================================================\n";
                cout << "       Thank You for Using Playlist Management       \n";
                cout << "====================================================\n";
                running = false;
                break;

            default:
                cout << "\nInvalid choice! Please try again.\n";
        }

        if (running)
        {
            cout << "\n----------------------------------------------------\n";
            cout << "Press Enter to continue...";
            cin.get();
        }
    }
}

