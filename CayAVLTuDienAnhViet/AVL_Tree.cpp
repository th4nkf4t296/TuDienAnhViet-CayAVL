#ifndef AVL_TREE_CPP
#define AVL_TREE_CPP
#include "AVL_Tree.h"
#include "StringProcess.h"

AVLNode* CreateAVLNode(ItemType x) {
    AVLNode* p = new AVLNode;
    if (p == NULL) {
        printf("\nKhong du bo nho de cap phat nut moi!");
        getch();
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
    switch (T1->BalFactor) {
    case LH:
        T->BalFactor = EH;
        T1->BalFactor = EH;
        break;
    case EH:
        T->BalFactor = LH;
        T1->BalFactor = RH;
        break;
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
    switch (T2->BalFactor) {
    case LH:
        T->BalFactor = RH;
        T1->BalFactor = EH;
        break;
    case EH:
        T->BalFactor = EH;
        T1->BalFactor = EH;
        break;
    case RH:
        T->BalFactor = EH;
        T1->BalFactor = LH;
        break;
    }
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
    switch (T2->BalFactor) {
    case RH:
        T->BalFactor = LH;
        T1->BalFactor = EH;
        break;
    case EH:
        T->BalFactor = EH;
        T1->BalFactor = EH;
        break;
    case LH:
        T->BalFactor = EH;
        T1->BalFactor = RH;
        break;
    }
    T2->BalFactor = EH;
    T = T2;
}

void RotateRR(AVLNode*& T) {
    AVLNode* T1 = T->Right;
    T->Right = T1->Left;
    T1->Left = T;
    switch (T1->BalFactor) {
    case RH:
        T->BalFactor = EH;
        T1->BalFactor = EH;
        break;
    case EH:
        T->BalFactor = RH;
        T1->BalFactor = LH;
        break;
    }
    T = T1;
}

int BalanceLeft(AVLNode*& T) {
    AVLNode* T1 = T->Left;
    switch (T1->BalFactor) {
    case LH:
        RotateLL(T);
        return 2;
    case EH:
        RotateLL(T);
        return 1;
    case RH:
        RotateLR(T);
        return 2;
    }
    return 0;
}

int BalanceRight(AVLNode*& T) {
    AVLNode* T1 = T->Right;
    switch (T1->BalFactor) {
    case RH:
        RotateRR(T);
        return 2;
    case EH:
        RotateRR(T);
        return 1;
    case LH:
        RotateRL(T);
        return 2;
    }
    return 0;
}

int InsertAVLNode(AVLNode*& T, AVLNode* p) {
    if (p == NULL)
        return -1;
    if (T == NULL) {
        T = p;
        return 2;
    }
    int Result;
    if (StringCompare(T->Info.Vocabulary, p->Info.Vocabulary) == 0)
        return 0;
    else if (StringCompare(T->Info.Vocabulary, p->Info.Vocabulary) == 1) {
        Result = InsertAVLNode(T->Left, p);
        if (Result < 2)
            return Result;
        switch (T->BalFactor) {
        case RH:
            T->BalFactor = EH;
            return 1;
        case EH:
            T->BalFactor = LH;
            return 2;
        case LH:
            return BalanceLeft(T);
        }
    }
    else {
        Result = InsertAVLNode(T->Right, p);
        if (Result < 2)
            return Result;
        switch (T->BalFactor) {
        case LH:
            T->BalFactor = EH;
            return 1;
        case EH:
            T->BalFactor = RH;
            return 2;
        case RH:
            return BalanceRight(T);
        }
    }
    return 0;
}

int SearchStandFor(AVLNode*& p, AVLNode*& q) {
    int Result;
    if (q->Left) {
        Result = SearchStandFor(p, q->Left);
        if (Result < 2)
            return Result;
        switch (q->BalFactor) {
        case LH:
            q->BalFactor = EH;
            return 2;
        case EH:
            q->BalFactor = RH;
            return 1;
        case RH:
            return BalanceRight(q);
        }
    }
    else {
        p->Info = q->Info;
        p = q;
        q = q->Right;
        return 2;
    }
    return 0;
}

int DeleteAVLNode(AVLNode*& T, ItemType x) {
    if (T == NULL)
        return 0;
    int Result;
    if (StringCompare(T->Info.Vocabulary, x.Vocabulary) == 1) {
        Result = DeleteAVLNode(T->Left, x);
        if (Result < 2)
            return Result;
        switch (T->BalFactor) {
        case LH:
            T->BalFactor = EH;
            return 2;
        case EH:
            T->BalFactor = RH;
            return 1;
        case RH:
            return BalanceRight(T);
        }
    }
    else if (StringCompare(T->Info.Vocabulary, x.Vocabulary) == -1) {
        Result = DeleteAVLNode(T->Right, x);
        if (Result < 2)
            return Result;
        switch (T->BalFactor) {
        case RH:
            T->BalFactor = EH;
            return 2;
        case EH:
            T->BalFactor = LH;
            return 1;
        case LH:
            return BalanceLeft(T);
        }
    }
    else {
        AVLNode* p = T;
        if (T->Left == NULL) {
            T = T->Right;
            delete p;
            return 2;
        }
        else if (T->Right == NULL) {
            T = T->Left;
            delete p;
            return 2;
        }
        else {
            Result = SearchStandFor(p, T->Right);
            if (Result < 2)
                return Result;
            switch (T->BalFactor) {
            case RH:
                T->BalFactor = EH;
                return 2;
            case EH:
                T->BalFactor = LH;
                return 1;
            case LH:
                return BalanceLeft(T);
            }
        }
    }
    return 0;
}

AVLNode* FindAVLNode(AVLNode* root, ItemType x) {
    if (root == NULL)
        return NULL;
    if (StringCompare(root->Info.Vocabulary, x.Vocabulary) == 0)
        return root;
    else if (StringCompare(root->Info.Vocabulary, x.Vocabulary) == 1)
        return FindAVLNode(root->Left, x);
    else
        return FindAVLNode(root->Right, x);
}

int DeleteAVLTree(AVLNode*& root) {
    if (root == NULL)
        return 0;
    DeleteAVLTree(root->Left);
    DeleteAVLTree(root->Right);
    delete root;
    root = NULL;
    return 1;
}

void ShowAVLTree(AVLNode*& T, int count, int& Flag) {
    if (T != NULL) {
        Flag = 1;
        if (count == 1) {
            printf("Tree root: %s\n{\n", T->Info.Vocabulary);
            count++;
        }

        if (T->Left != NULL && T->Right != NULL)
            printf("%s: %s LeftChild: %s RightChild: %s\n", T->Info.Vocabulary, T->Info.Meaning, T->Left->Info.Vocabulary, T->Right->Info.Vocabulary);
        else if (T->Left == NULL && T->Right != NULL)
            printf("%s: %s LeftChild: NULL RightChild: %s\n", T->Info.Vocabulary, T->Info.Meaning, T->Right->Info.Vocabulary);
        else if (T->Left != NULL && T->Right == NULL)
            printf("%s: %s LeftChild: %s RightChild: NULL\n", T->Info.Vocabulary, T->Info.Meaning, T->Left->Info.Vocabulary);
        else
            printf("%s: %s LeftChild: NULL RightChild: NULL\n", T->Info.Vocabulary, T->Info.Meaning);

        if (T->Left != NULL)
            ShowAVLTree(T->Left, count, Flag);
        if (T->Right != NULL)
            ShowAVLTree(T->Right, count, Flag);
    }
    else if (T == NULL && count == 1) {
        Flag = 0;
        printf("Tree root: NULL\n");
    }
}
#endif