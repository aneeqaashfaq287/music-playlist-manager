#include "SongList.h"
#include <iostream>
#include <utility>

SongList::SongList() : head(nullptr), count(0) {}
SongList::~SongList() { clear(); }

bool SongList::contains(int id) const {
    for (Node* p=head; p; p=p->next) if (p->data.songID==id) return true;
    return false;
}
bool SongList::insertAtHead(const Song& song) {
    if (contains(song.songID)) return false;
    Node* n=new Node(song); n->next=head; head=n; ++count; return true;
}
bool SongList::insertAtTail(const Song& song) {
    if (contains(song.songID)) return false;
    Node* n=new Node(song);
    if (!head) head=n;
    else { Node* p=head; while(p->next) p=p->next; p->next=n; }
    ++count; return true;
}
bool SongList::insertAtIndex(const Song& song,int index) {
    if(index<0 || static_cast<std::size_t>(index)>count || contains(song.songID)) return false;
    if(index==0) return insertAtHead(song);
    Node* p=head; for(int i=0;i<index-1;++i) p=p->next;
    Node* n=new Node(song); n->next=p->next; p->next=n; ++count; return true;
}
bool SongList::removeAtHead() {
    if(!head) return false;
    Node* old=head; head=head->next; delete old; --count; return true;
}
bool SongList::removeAtIndex(int index) {
    if(index<0 || static_cast<std::size_t>(index)>=count) return false;
    if(index==0) return removeAtHead();
    Node* p=head; for(int i=0;i<index-1;++i) p=p->next;
    Node* old=p->next; p->next=old->next; delete old; --count; return true;
}
bool SongList::removeByID(int id) {
    if(!head) return false;
    if(head->data.songID==id) return removeAtHead();
    Node* p=head;
    while(p->next && p->next->data.songID!=id) p=p->next;
    if(!p->next) return false;
    Node* old=p->next; p->next=old->next; delete old; --count; return true;
}
bool SongList::search(int id,Song& result) const {
    for(Node* p=head;p;p=p->next) if(p->data.songID==id){result=p->data;return true;}
    return false;
}
bool SongList::updatePlayStatus(int id,bool played) {
    for(Node* p=head;p;p=p->next) if(p->data.songID==id){p->data.isPlaying=played;return true;}
    return false;
}
void SongList::display() const {
    if(!head){std::cout<<"No songs in collection.\n";return;}
    for(Node* p=head;p;p=p->next) std::cout<<p->data<<'\n';
}
void SongList::reverse() {
    Node *prev=nullptr,*cur=head,*next=nullptr;
    while(cur){next=cur->next;cur->next=prev;prev=cur;cur=next;} head=prev;
}
void SongList::sortByID() {
    for(Node* i=head;i;i=i->next) for(Node* j=i->next;j;j=j->next)
        if(i->data.songID>j->data.songID) std::swap(i->data,j->data);
}
bool SongList::swapByID(int a,int b) {
    Node *x=nullptr,*y=nullptr;
    for(Node* p=head;p;p=p->next){if(p->data.songID==a)x=p;if(p->data.songID==b)y=p;}
    if(!x||!y)return false;
    std::swap(x->data,y->data);return true;
}
std::size_t SongList::size() const{return count;}
bool SongList::empty() const{return head==nullptr;}
void SongList::clear(){while(head){Node* n=head;head=head->next;delete n;}count=0;}
