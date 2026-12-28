#ifndef AVL_TREE_H
#define AVL_TREE_H

#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include <string.h>

// Các hằng số chỉ hệ số cân bằng (Balance Factor)
#define LH -1   // Lệch trái
#define EH  0   // Cân bằng
#define RH  1   // Lệch phải

// ====== Khai báo kiểu dữ liệu từ điển ======
typedef struct {
    char Vocabulary[20];  // từ tiếng Anh
    char Meaning[50];     // nghĩa tiếng Việt
} ItemType;

// ====== Cấu trúc nút AVL ======
struct AVLNode {
    ItemType Info;        // dữ liệu từ điển
    int BalFactor;        // hệ số cân bằng
    AVLNode* Left;        // con trái
    AVLNode* Right;       // con phải
};

// ====== Cấu trúc cây AVL (nếu dùng thêm) ======
struct AVLTree {
    AVLNode* Root;
};

// ====== Các hàm khởi tạo và xoay ======
AVLNode* CreateAVLNode(ItemType x);
void InitAVLTree(AVLTree& avl);

void RotateLL(AVLNode*& T);
void RotateLR(AVLNode*& T);
void RotateRL(AVLNode*& T);
void RotateRR(AVLNode*& T);

int BalanceLeft(AVLNode*& T);
int BalanceRight(AVLNode*& T);

// ====== Các hàm thao tác trên cây AVL ======
int InsertAVLNode(AVLNode*& T, AVLNode* p);
int DeleteAVLNode(AVLNode*& T, ItemType x);
int SearchStandFor(AVLNode*& p, AVLNode*& q);
AVLNode* FindAVLNode(AVLNode* root, ItemType x);
int DeleteAVLTree(AVLNode*& root);

// ====== Xuất và ghi cây AVL ======
void ShowAVLTree(AVLNode*& T, int count, int& Flag);
void WriteAVLTree(FILE* fileName, AVLNode* T);

#endif // AVL_TREE_H
