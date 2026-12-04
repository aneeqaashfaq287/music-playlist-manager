#include "Playlist.h"
#include <iostream>

bool Playlist::addSong(const Song& b){
    if(songs.contains(b.songID)){std::cout<<"Song ID already exists.\n";return false;}
    if(!songs.insertAtTail(b))return false;
    circularSongs.insert(b);doublySongs.append(b);songIndex.Insert(b);
    bool collided=false;songHash.Insert(b,collided);
    std::cout<<"Song added to playlist and indexed in BST and Hash Table (index "<<songHash.HashFunction(b.songID)<<").\n";
    if(collided)std::cout<<"Collision detected: index "<<songHash.HashFunction(b.songID)<<" already had a song, so the new song was chained in the same index.\n";
    return true;
}
// Lab 09: song lookup now goes through the hash table (O(1) on average).
bool Playlist::findSong(int id,Song& result) const{return songHash.Search(id,result);}
bool Playlist::removeSong(int id){
    Song found;if(!songs.search(id,found)){std::cout<<"Song not found.\n";return false;}
    if(found.isPlaying){std::cout<<"Stop this song before removing it.\n";return false;}
    songs.removeByID(id);circularSongs.removeByID(id);doublySongs.removeByID(id);songIndex.Remove(id);songHash.Remove(id);
    std::cout<<"Song removed from all collection indexes (including Hash Table).\n";
    return true;
}
bool Playlist::playSong(int id){
    Song b;if(!songs.search(id,b)){std::cout<<"Song not found.\n";return false;}
    if(b.isPlaying){std::cout<<"Song is already playing.\n";return false;}
    songs.updatePlayStatus(id,true);songHash.UpdatePlayStatus(id,true);b.isPlaying=true;session.recordPlay(b);
    std::cout<<"Now playing.\n";return true;
}
bool Playlist::replaySong(int id){
    Song b;if(!songs.search(id,b)){std::cout<<"Song not found.\n";return false;}
    if(!b.isPlaying){std::cout<<"This song is not currently playing.\n";return false;}
    songs.updatePlayStatus(id,false);songHash.UpdatePlayStatus(id,false);b.isPlaying=false;session.addReplayRequest(b);
    std::cout<<"Playback stopped; song added to the replay queue.\n";return true;
}
void Playlist::addNormalRequest(int id){Song b;if(findSong(id,b)){normalRequests.enqueue(b);std::cout<<"Normal request queued.\n";}else std::cout<<"Song not found.\n";}
void Playlist::addPriorityRequest(int id,int priority){Song b;if(findSong(id,b)){urgentRequests.enqueue(b,priority);std::cout<<"Priority request queued.\n";}else std::cout<<"Song not found.\n";}
void Playlist::processNormalRequest(){Song b;if(normalRequests.dequeue(b))std::cout<<"Processed normal request: "<<b<<'\n';else std::cout<<"No normal requests.\n";}
void Playlist::processPriorityRequest(){Song b;if(urgentRequests.dequeue(b))std::cout<<"Processed highest-priority request: "<<b<<'\n';else std::cout<<"No priority requests.\n";}
void Playlist::showAllSongs() const{songs.display();}
void Playlist::showCircularSongs() const{circularSongs.display();}
void Playlist::rotateCircularSongs(){circularSongs.rotate();std::cout<<"Circular list rotated.\n";}
void Playlist::showDoublyForward() const{doublySongs.displayForward();}
void Playlist::showDoublyBackward() const{doublySongs.displayBackward();}
void Playlist::showPlayHistory() const{session.showPlayHistory();}
void Playlist::showPendingPlays() const{session.showPendingPlays();}
void Playlist::undoLastPlay(){Song b;if(session.undoLastPlay(b)){songs.updatePlayStatus(b.songID,false);songHash.UpdatePlayStatus(b.songID,false);std::cout<<"Last play removed from history for ID "<<b.songID<<".\n";}else std::cout<<"Play stack is empty.\n";}
void Playlist::showBSTInOrder() const{songIndex.InOrder();}
void Playlist::showBSTPreOrder() const{songIndex.PreOrder();}
void Playlist::showBSTPostOrder() const{songIndex.PostOrder();}
void Playlist::showMinimumSong() const{Song b;if(songIndex.FindMinimum(b))std::cout<<b<<'\n';else std::cout<<"Tree is empty.\n";}
void Playlist::showMaximumSong() const{Song b;if(songIndex.FindMaximum(b))std::cout<<b<<'\n';else std::cout<<"Tree is empty.\n";}
void Playlist::showNormalQueue() const{normalRequests.display();}
void Playlist::showPriorityQueue() const{urgentRequests.display();}
void Playlist::sortSongs(){songs.sortByID();std::cout<<"Singly linked list sorted by Song ID.\n";}
void Playlist::reverseSongs(){songs.reverse();std::cout<<"Singly linked list reversed.\n";}
void Playlist::showCollectionStatus() const{std::cout<<"Song count: "<<songs.size()<<"\n";}
void Playlist::showHashTable() const{std::cout<<"Hash Table (h(key) = SongID mod "<<HashTable::TABLE_SIZE<<"):\n";songHash.Display();}
void Playlist::searchSongHashTrace(int id) const{songHash.SearchWithTrace(id);}
void Playlist::showHashStatistics() const{songHash.ShowStatistics();}
void Playlist::loadSampleSongs(){
    addSong(Song(101,"Midnight Drive","Artist A"));
    addSong(Song(102,"Blue Skies","Artist B"));
    addSong(Song(115,"Golden Hour","Artist C"));
    addSong(Song(121,"Ocean Lights","Artist D"));
    addSong(Song(131,"City Echoes","Artist E"));
}

