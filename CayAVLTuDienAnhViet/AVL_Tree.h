#ifndef AVL_TREE_H
#define AVL_TREE_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define LH -1
#define EH  0
#define RH  1

#define VOCAB_MAX   64
#define MEANING_MAX 160

typedef struct {
    char Vocabulary[VOCAB_MAX];
    char Meaning[MEANING_MAX];
} ItemType;

struct AVLNode {
    ItemType Info;
    int BalFactor;
    AVLNode* Left;
    AVLNode* Right;
};

struct AVLTree {
    AVLNode* Root;
};

AVLNode* CreateAVLNode(ItemType x);
void InitAVLTree(AVLTree& avl);

void RotateLL(AVLNode*& T);
void RotateLR(AVLNode*& T);
void RotateRL(AVLNode*& T);
void RotateRR(AVLNode*& T);

int BalanceLeft(AVLNode*& T);
int BalanceRight(AVLNode*& T);

int InsertAVLNode(AVLNode*& T, AVLNode* p);
int DeleteAVLNode(AVLNode*& T, ItemType x);
int SearchStandFor(AVLNode*& p, AVLNode*& q);
AVLNode* FindAVLNode(AVLNode* root, ItemType x);
int DeleteAVLTree(AVLNode*& root);

int GetAVLHeight(const AVLNode* T);
int IsAVLBalanced(const AVLNode* T);
int CountAVLNodes(const AVLNode* T);
void SearchByPrefix(const AVLNode* T, const char* prefix, int& foundCount);

void ShowAVLTree(AVLNode* T, int depth);
void WriteAVLTree(FILE* fileName, AVLNode* T);

#endif
