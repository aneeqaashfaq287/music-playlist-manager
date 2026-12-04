#include "Queue.h"
#include <iostream>
Queue::Queue():frontNode(nullptr),rearNode(nullptr),count(0){}
Queue::~Queue(){clear();}
void Queue::enqueue(const Song& b){auto* n=new SongRequestNode(b);if(!rearNode)frontNode=rearNode=n;else{rearNode->next=n;rearNode=n;}++count;}
bool Queue::dequeue(Song& result){if(!frontNode)return false;auto* n=frontNode;result=n->data;frontNode=n->next;if(!frontNode)rearNode=nullptr;delete n;--count;return true;}
bool Queue::peek(Song& result) const{if(!frontNode)return false;result=frontNode->data;return true;}
bool Queue::isEmpty() const{return frontNode==nullptr;}
std::size_t Queue::size() const{return count;}
void Queue::display() const{if(!frontNode){std::cout<<"Queue is empty.\n";return;}for(auto* p=frontNode;p;p=p->next)std::cout<<p->data<<'\n';}
void Queue::clear(){while(frontNode){auto* n=frontNode;frontNode=frontNode->next;delete n;}rearNode=nullptr;count=0;}
