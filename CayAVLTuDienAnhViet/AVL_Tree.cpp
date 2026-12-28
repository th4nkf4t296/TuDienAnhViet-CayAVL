#include "AVL_Tree.h"
#include "StringProcess.h"
#include <ctype.h>
#include <new>

AVLNode* CreateAVLNode(ItemType x) {
    AVLNode* p = new (std::nothrow) AVLNode;
    if (!p) {
        fprintf(stderr, "[ERROR] Khong du bo nho de cap phat nut moi!\n");
        return NULL;
    }
    p->BalFactor = EH;
    p->Info = x;
    p->Left = NULL;
    p->Right = NULL;
    return p;
}

void InitAVLTree(AVLTree& avl) {
    avl.Root = NULL;
}

void RotateLL(AVLNode*& T) {
    AVLNode* T1 = T->Left;
    T->Left = T1->Right;
    T1->Right = T;
    if (T1->BalFactor == LH) {
        T->BalFactor = EH;
        T1->BalFactor = EH;
    } else {
        T->BalFactor = LH;
        T1->BalFactor = RH;
    }
    T = T1;
}

void RotateLR(AVLNode*& T) {
    AVLNode* T1 = T->Left;
    AVLNode* T2 = T1->Right;
    T1->Right = T2->Left;
    T2->Left = T1;
    T->Left = T2->Right;
    T2->Right = T;
    T->BalFactor  = (T2->BalFactor == LH) ? RH : EH;
    T1->BalFactor = (T2->BalFactor == RH) ? LH : EH;
    T2->BalFactor = EH;
    T = T2;
}

void RotateRL(AVLNode*& T) {
    AVLNode* T1 = T->Right;
    AVLNode* T2 = T1->Left;
    T1->Left = T2->Right;
    T2->Right = T1;
    T->Right = T2->Left;
    T2->Left = T;
    T->BalFactor  = (T2->BalFactor == RH) ? LH : EH;
    T1->BalFactor = (T2->BalFactor == LH) ? RH : EH;
    T2->BalFactor = EH;
    T = T2;
}

void RotateRR(AVLNode*& T) {
    AVLNode* T1 = T->Right;
    T->Right = T1->Left;
    T1->Left = T;
    if (T1->BalFactor == RH) {
        T->BalFactor = EH;
        T1->BalFactor = EH;
    } else {
        T->BalFactor = RH;
        T1->BalFactor = LH;
    }
    T = T1;
}

int BalanceLeft(AVLNode*& T) {
    AVLNode* T1 = T->Left;
    if (T1->BalFactor == LH) { RotateLL(T); return 2; }
    if (T1->BalFactor == EH) { RotateLL(T); return 1; }
    if (T1->BalFactor == RH) { RotateLR(T); return 2; }
    return 0;
}

int BalanceRight(AVLNode*& T) {
    AVLNode* T1 = T->Right;
    if (T1->BalFactor == RH) { RotateRR(T); return 2; }
    if (T1->BalFactor == EH) { RotateRR(T); return 1; }
    if (T1->BalFactor == LH) { RotateRL(T); return 2; }
    return 0;
}

int InsertAVLNode(AVLNode*& T, AVLNode* p) {
    if (!p) return -1;
    if (!T) { T = p; return 2; }
    int cmp = StringCompare(T->Info.Vocabulary, p->Info.Vocabulary);
    if (cmp == 0) return 0;

    if (cmp > 0) {
        int res = InsertAVLNode(T->Left, p);
        if (res < 2) return res;
        if (T->BalFactor == RH) { T->BalFactor = EH; return 1; }
        if (T->BalFactor == EH) { T->BalFactor = LH; return 2; }
        BalanceLeft(T);
        return 1; // sau khi xoay luc chen, chieu cao cay con tro ve nhu cu
    } else {
        int res = InsertAVLNode(T->Right, p);
        if (res < 2) return res;
        if (T->BalFactor == LH) { T->BalFactor = EH; return 1; }
        if (T->BalFactor == EH) { T->BalFactor = RH; return 2; }
        BalanceRight(T);
        return 1; // sau khi xoay luc chen, chieu cao cay con tro ve nhu cu
    }
}

int SearchStandFor(AVLNode*& p, AVLNode*& q) {
    if (q->Left) {
        int res = SearchStandFor(p, q->Left);
        if (res < 2) return res;
        if (q->BalFactor == LH) { q->BalFactor = EH; return 2; }
        if (q->BalFactor == EH) { q->BalFactor = RH; return 1; }
        return BalanceRight(q);
    }
    p->Info = q->Info;
    p = q;
    q = q->Right;
    return 2;
}

int DeleteAVLNode(AVLNode*& T, ItemType x) {
    if (!T) return 0;
    int cmp = StringCompare(T->Info.Vocabulary, x.Vocabulary);
    if (cmp > 0) {
        int res = DeleteAVLNode(T->Left, x);
        if (res < 2) return res;
        if (T->BalFactor == LH) { T->BalFactor = EH; return 2; }
        if (T->BalFactor == EH) { T->BalFactor = RH; return 1; }
        return BalanceRight(T);
    }
    if (cmp < 0) {
        int res = DeleteAVLNode(T->Right, x);
        if (res < 2) return res;
        if (T->BalFactor == RH) { T->BalFactor = EH; return 2; }
        if (T->BalFactor == EH) { T->BalFactor = LH; return 1; }
        return BalanceLeft(T);
    }
    AVLNode* p = T;
    if (!T->Left) {
        T = T->Right;
        delete p;
        return 2;
    }
    if (!T->Right) {
        T = T->Left;
        delete p;
        return 2;
    }
    int res = SearchStandFor(p, T->Right);
    delete p;
    if (res < 2) return res;
    if (T->BalFactor == RH) { T->BalFactor = EH; return 2; }
    if (T->BalFactor == EH) { T->BalFactor = LH; return 1; }
    return BalanceLeft(T);
}

AVLNode* FindAVLNode(AVLNode* root, ItemType x) {
    AVLNode* cur = root;
    while (cur) {
        int cmp = StringCompare(cur->Info.Vocabulary, x.Vocabulary);
        if (cmp == 0) return cur;
        cur = (cmp > 0) ? cur->Left : cur->Right;
    }
    return NULL;
}

int DeleteAVLTree(AVLNode*& root) {
    if (!root) return 0;
    DeleteAVLTree(root->Left);
    DeleteAVLTree(root->Right);
    delete root;
    root = NULL;
    return 1;
}

int GetAVLHeight(const AVLNode* T) {
    if (!T) return 0;
    int lh = GetAVLHeight(T->Left);
    int rh = GetAVLHeight(T->Right);
    return (lh > rh ? lh : rh) + 1;
}

int IsAVLBalanced(const AVLNode* T) {
    if (!T) return 1;
    int lh = GetAVLHeight(T->Left);
    int rh = GetAVLHeight(T->Right);
    if (lh - rh > 1 || rh - lh > 1) return 0;
    return IsAVLBalanced(T->Left) && IsAVLBalanced(T->Right);
}

int CountAVLNodes(const AVLNode* T) {
    if (!T) return 0;
    return 1 + CountAVLNodes(T->Left) + CountAVLNodes(T->Right);
}

static int StartsWithIgnoreCase(const char* word, const char* prefix) {
    while (*prefix) {
        if (!*word || tolower((unsigned char)*word) != tolower((unsigned char)*prefix))
            return 0;
        word++;
        prefix++;
    }
    return 1;
}

void SearchByPrefix(const AVLNode* T, const char* prefix, int& foundCount) {
    if (!T) return;
    SearchByPrefix(T->Left, prefix, foundCount);
    if (StartsWithIgnoreCase(T->Info.Vocabulary, prefix)) {
        printf("  \x1b[96m%-18s\x1b[0m : %s\n", T->Info.Vocabulary, T->Info.Meaning);
        foundCount++;
    }
    SearchByPrefix(T->Right, prefix, foundCount);
}

void ShowAVLTree(AVLNode* T, int depth) {
    if (!T) return;
    for (int i = 0; i < depth; i++) printf("  ");
    int h = GetAVLHeight(T);
    const char* bfColor = (T->BalFactor == EH) ? "\x1b[92m" : "\x1b[93m";
    printf("%s[%+d|H%d]\x1b[0m \x1b[96m%s\x1b[0m : %s\n",
           bfColor, T->BalFactor, h, T->Info.Vocabulary, T->Info.Meaning);
    ShowAVLTree(T->Left, depth + 1);
    ShowAVLTree(T->Right, depth + 1);
}
