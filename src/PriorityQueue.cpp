#include "PriorityQueue.h"
#include <iostream>
PriorityQueue::PriorityQueue():frontNode(nullptr),count(0){}
PriorityQueue::~PriorityQueue(){clear();}
void PriorityQueue::enqueue(const Song& b,int priority){
    auto* n=new PriorityRequestNode(b,priority);
    if(!frontNode||priority>frontNode->priority){n->next=frontNode;frontNode=n;}
    else{auto* p=frontNode;while(p->next&&p->next->priority>=priority)p=p->next;n->next=p->next;p->next=n;}
    ++count;
}
bool PriorityQueue::dequeue(Song& result){if(!frontNode)return false;auto* n=frontNode;result=n->data;frontNode=n->next;delete n;--count;return true;}
bool PriorityQueue::peek(Song& result,int& priority) const{if(!frontNode)return false;result=frontNode->data;priority=frontNode->priority;return true;}
bool PriorityQueue::isEmpty() const{return frontNode==nullptr;}
std::size_t PriorityQueue::size() const{return count;}
void PriorityQueue::display() const{if(!frontNode){std::cout<<"Priority queue is empty.\n";return;}for(auto* p=frontNode;p;p=p->next)std::cout<<"Priority "<<p->priority<<" | "<<p->data<<'\n';}
void PriorityQueue::clear(){while(frontNode){auto* n=frontNode;frontNode=frontNode->next;delete n;}count=0;}
