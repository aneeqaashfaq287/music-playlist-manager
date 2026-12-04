#include "PlaylistSongList.h"
#include <iostream>
PlaylistSongList::PlaylistSongList():head(nullptr),tail(nullptr),count(0){}
PlaylistSongList::~PlaylistSongList(){clear();}
bool PlaylistSongList::append(const Song& b){
    Song existing;if(search(b.songID,existing))return false;
    auto* n=new PlaylistSongNode(b);
    if(!tail)head=tail=n;else{n->prev=tail;tail->next=n;tail=n;}
    ++count;return true;
}
bool PlaylistSongList::removeByID(int id){
    auto* p=head;while(p&&p->data.songID!=id)p=p->next;if(!p)return false;
    if(p->prev)p->prev->next=p->next;else head=p->next;
    if(p->next)p->next->prev=p->prev;else tail=p->prev;
    delete p;--count;return true;
}
bool PlaylistSongList::search(int id,Song& result) const{for(auto* p=head;p;p=p->next)if(p->data.songID==id){result=p->data;return true;}return false;}
void PlaylistSongList::displayForward() const{if(!head){std::cout<<"Doubly linked list is empty.\n";return;}for(auto* p=head;p;p=p->next)std::cout<<p->data<<'\n';}
void PlaylistSongList::displayBackward() const{if(!tail){std::cout<<"Doubly linked list is empty.\n";return;}for(auto* p=tail;p;p=p->prev)std::cout<<p->data<<'\n';}
std::size_t PlaylistSongList::size() const{return count;}
void PlaylistSongList::clear(){while(head){auto* n=head;head=head->next;delete n;}tail=nullptr;count=0;}
