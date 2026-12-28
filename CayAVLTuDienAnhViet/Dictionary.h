#ifndef _DICTIONARY_H
#define _DICTIONARY_H

#include "AVL_Tree.h"

void LoadDictionary(const char* filename, AVLTree& avl, int& countWord);
void WriteInformationAVLNode(FILE* fio, ItemType x);
int WriteDictionary(const char* fileName, AVLTree avl);
int WriteAddDictionary(const char* fileName, ItemType x);

#endif
