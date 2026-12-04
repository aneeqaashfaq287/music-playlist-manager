#include "CircularSongList.h"
#include <iostream>
CircularSongList::CircularSongList():tail(nullptr),count(0){}
CircularSongList::~CircularSongList(){clear();}
bool CircularSongList::insert(const Song& b){
    Song existing; if(search(b.songID,existing)) return false;
    auto* n=new CircularSongNode(b);
    if(!tail){tail=n;n->next=n;}
    else{n->next=tail->next;tail->next=n;tail=n;}
    ++count;return true;
}
bool CircularSongList::removeByID(int id){
    if(!tail)return false;
    CircularSongNode* prev=tail;CircularSongNode* cur=tail->next;
    do{
        if(cur->data.songID==id){
            if(cur==prev)tail=nullptr;
            else{prev->next=cur->next;if(cur==tail)tail=prev;}
            delete cur;--count;return true;
        }
        prev=cur;cur=cur->next;
    }while(cur!=tail->next);
    return false;
}
bool CircularSongList::search(int id,Song& result) const{
    if(!tail)return false;
    auto* p=tail->next;
    do{if(p->data.songID==id){result=p->data;return true;}p=p->next;}while(p!=tail->next);
    return false;
}
void CircularSongList::display() const{
    if(!tail){std::cout<<"Circular list is empty.\n";return;}
    auto* p=tail->next;do{std::cout<<p->data<<'\n';p=p->next;}while(p!=tail->next);
}
void CircularSongList::rotate(){if(tail)tail=tail->next;}
std::size_t CircularSongList::size() const{return count;}
void CircularSongList::clear(){if(!tail){count=0;return;}auto* start=tail->next;tail->next=nullptr;while(start){auto* n=start;start=start->next;delete n;}tail=nullptr;count=0;}
