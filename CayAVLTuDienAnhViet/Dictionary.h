// file Header Dictionary.h lưu trữ các hàm thực hiện các yêu cầu trong đề bài

#ifndef _DICTIONARY_H
#define _DICTIONARY_H

#include "AVL_Tree.h"
#include "StringProcess.h"

// Đọc từ điển từ file và lưu vào cây AVL
void LoadDictionary(char* filename, AVLTree& avl, int& countWord);

// Ghi thông tin 1 nút AVL ra file
void WriteInformationAVLNode(FILE* fio, ItemType x);

// Ghi toàn bộ cây AVL ra file (duyệt giữa)
void WriteAVLTree(FILE* fio, AVLNode* T);

// Ghi toàn bộ cây từ điển ra file
void WriteDictionary(char* fileName, AVLTree avl);

// Ghi thêm 1 từ mới vào file từ điển
void WriteAddDictionary(char* fileName, ItemType x);

#endif
