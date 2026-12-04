#include "BinarySearchTree.h"
#include <iostream>
BinarySearchTree::BinarySearchTree():root(nullptr){}
BinarySearchTree::~BinarySearchTree(){Clear();}
TreeNode* BinarySearchTree::insertNode(TreeNode* n,const Song& b,bool& inserted){
    if(!n){inserted=true;return new TreeNode(b);}
    if(b.songID<n->data.songID)n->left=insertNode(n->left,b,inserted);
    else if(b.songID>n->data.songID)n->right=insertNode(n->right,b,inserted);
    return n;
}
bool BinarySearchTree::Insert(const Song& b){bool inserted=false;root=insertNode(root,b,inserted);return inserted;}
TreeNode* BinarySearchTree::searchNode(TreeNode* n,int id) const{if(!n||n->data.songID==id)return n;return id<n->data.songID?searchNode(n->left,id):searchNode(n->right,id);}
bool BinarySearchTree::Search(int id,Song& b) const{auto* n=searchNode(root,id);if(!n)return false;b=n->data;return true;}
TreeNode* BinarySearchTree::removeNode(TreeNode* n,int id,bool& removed){
    if(!n)return nullptr;
    if(id<n->data.songID)n->left=removeNode(n->left,id,removed);
    else if(id>n->data.songID)n->right=removeNode(n->right,id,removed);
    else{
        removed=true;
        if(!n->left){TreeNode* r=n->right;delete n;return r;}
        if(!n->right){TreeNode* l=n->left;delete n;return l;}
        TreeNode* successor=minimumNode(n->right);
        n->data=successor->data;
        bool ignored=false;
        n->right=removeNode(n->right,successor->data.songID,ignored);
    }
    return n;
}
bool BinarySearchTree::Remove(int id){bool removed=false;root=removeNode(root,id,removed);return removed;}
void BinarySearchTree::inOrderNode(TreeNode* n) const{if(!n)return;inOrderNode(n->left);std::cout<<n->data<<'\n';inOrderNode(n->right);}
void BinarySearchTree::preOrderNode(TreeNode* n) const{if(!n)return;std::cout<<n->data<<'\n';preOrderNode(n->left);preOrderNode(n->right);}
void BinarySearchTree::postOrderNode(TreeNode* n) const{if(!n)return;postOrderNode(n->left);postOrderNode(n->right);std::cout<<n->data<<'\n';}
TreeNode* BinarySearchTree::minimumNode(TreeNode* n) const{if(!n)return nullptr;while(n->left)n=n->left;return n;}
TreeNode* BinarySearchTree::maximumNode(TreeNode* n) const{if(!n)return nullptr;while(n->right)n=n->right;return n;}
bool BinarySearchTree::FindMinimum(Song& b) const{auto* n=minimumNode(root);if(!n)return false;b=n->data;return true;}
bool BinarySearchTree::FindMaximum(Song& b) const{auto* n=maximumNode(root);if(!n)return false;b=n->data;return true;}
void BinarySearchTree::clearNode(TreeNode* n){if(!n)return;clearNode(n->left);clearNode(n->right);delete n;}
void BinarySearchTree::Clear(){clearNode(root);root=nullptr;}
void BinarySearchTree::InOrder() const{if(!root){std::cout<<"Tree is empty.\n";return;}inOrderNode(root);}
void BinarySearchTree::PreOrder() const{if(!root){std::cout<<"Tree is empty.\n";return;}preOrderNode(root);}
void BinarySearchTree::PostOrder() const{if(!root){std::cout<<"Tree is empty.\n";return;}postOrderNode(root);}
