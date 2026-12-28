#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <assert.h>
#include <windows.h>
#include "AVL_Tree.h"
#include "Dictionary.h"

#define DIC_FILE "dic.txt"

// Bat mau ANSI tren Windows Console
static void EnableAnsiColors() {
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    if (hOut == INVALID_HANDLE_VALUE) return;
    DWORD mode = 0;
    if (GetConsoleMode(hOut, &mode)) {
        SetConsoleMode(hOut, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
    }
}

// Doc 1 dong an toan, cat khoang trang dau/cuoi, bao cao neu bi cat do vuot buffer
static int ReadLineTrimmed(char* buf, size_t maxLen, int* outTruncated) {
    if (outTruncated) *outTruncated = 0;
    if (!fgets(buf, (int)maxLen, stdin)) return 0;

    size_t len = strlen(buf);
    if (len > 0 && buf[len - 1] != '\n') {
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF) {}
        if (outTruncated) *outTruncated = 1;
    } else if (len > 0) {
        buf[--len] = '\0';
    }
    while (len > 0 && isspace((unsigned char)buf[len - 1])) buf[--len] = '\0';
    char* start = buf;
    while (*start && isspace((unsigned char)*start)) start++;
    if (start != buf) memmove(buf, start, strlen(start) + 1);
    return 1;
}

static int ReadMenuChoice() {
    char buf[32];
    if (!ReadLineTrimmed(buf, sizeof(buf), NULL) || buf[0] == '\0') return -1;
    for (size_t i = 0; buf[i]; i++) {
        if (!isdigit((unsigned char)buf[i])) return -1;
    }
    return atoi(buf);
}

static int ValidateField(const char* text, const char* label, int truncated) {
    if (truncated) {
        printf("\x1b[93m[CANH BAO]\x1b[0m %s qua dai va da bi cat bot cho an toan!\n", label);
    }
    if (text[0] == '\0') {
        printf("\x1b[91m[LOI]\x1b[0m %s khong duoc de trong!\n", label);
        return 0;
    }
    if (strchr(text, ':') != NULL) {
        printf("\x1b[91m[LOI]\x1b[0m %s khong duoc chua ky tu ':' (lam hong dinh dang file dic.txt)!\n", label);
        return 0;
    }
    return 1;
}

static int ConfirmYN(const char* prompt) {
    char ans[16];
    printf("\x1b[93m%s (Y/N): \x1b[0m", prompt);
    if (!ReadLineTrimmed(ans, sizeof(ans), NULL)) return 0;
    return (ans[0] == 'y' || ans[0] == 'Y');
}

static void ShowMenu(int countWord, int height) {
    printf("\n\x1b[96m+----------------------------------------------+\x1b[0m\n");
    printf("\x1b[96m|\x1b[0m  \x1b[1;97mTU DIEN ANH - VIET (CAY AVL)\x1b[0m                \x1b[96m|\x1b[0m\n");
    printf("\x1b[96m|\x1b[0m  Tu vung: \x1b[92m%-4d\x1b[0m | Chieu cao cay: \x1b[93m%-3d\x1b[0m          \x1b[96m|\x1b[0m\n", countWord, height);
    printf("\x1b[96m+----------------------------------------------+\x1b[0m\n");
    printf("  \x1b[96m1.\x1b[0m Tra nghia mot tu (chinh xac)\n");
    printf("  \x1b[96m2.\x1b[0m Them tu vung moi\n");
    printf("  \x1b[96m3.\x1b[0m Xoa tu vung (co xac nhan Y/N)\n");
    printf("  \x1b[96m4.\x1b[0m Hien thi cau truc cay AVL [BF|H]\n");
    printf("  \x1b[96m5.\x1b[0m Cap nhat nghia cua tu\n");
    printf("  \x1b[96m6.\x1b[0m Tim kiem theo tien to (prefix)\n");
    printf("  \x1b[91m0.\x1b[0m Thoat chuong trinh\n");
}

// Tu kiem thu cau truc & 4 phep quay LL/RR/LR/RL: chay voi co --test
#define CHECK(cond, msg) do { if (!(cond)) { fprintf(stderr, "FAIL: %s (line %d)\n", (msg), __LINE__); return 1; } } while (0)

static int RunSelfCheck() {
    AVLTree t;
    InitAVLTree(t);
    const char* words[] = {
        "mango", "banana", "apple", "cherry", "date", "elderberry", "fig",
        "grape", "honeydew", "kiwi", "lemon", "orange", "papaya", "quince",
        "raspberry", "strawberry", "tangerine", "ugli", "vanilla", "watermelon"
    };
    int n = (int)(sizeof(words) / sizeof(words[0]));
    for (int i = 0; i < n; i++) {
        ItemType it;
        strncpy(it.Vocabulary, words[i], VOCAB_MAX - 1);
        it.Vocabulary[VOCAB_MAX - 1] = '\0';
        snprintf(it.Meaning, MEANING_MAX, "nghia-%d", i);
        int rc = InsertAVLNode(t.Root, CreateAVLNode(it));
        CHECK(rc > 0, words[i]);
        CHECK(IsAVLBalanced(t.Root), "unbalanced after insert");
    }
    // Khong cho chen trung
    ItemType dup;
    strcpy(dup.Vocabulary, "mango");
    strcpy(dup.Meaning, "trung");
    AVLNode* dupNode = CreateAVLNode(dup);
    CHECK(InsertAVLNode(t.Root, dupNode) == 0, "duplicate should return 0");
    delete dupNode;

    // Xoa mot so nut bao gom nut co 2 con & kiem tra van can bang
    const char* toDel[] = { "mango", "apple", "kiwi", "watermelon", "fig" };
    for (int i = 0; i < 5; i++) {
        ItemType del;
        strcpy(del.Vocabulary, toDel[i]);
        int drc = DeleteAVLNode(t.Root, del);
        CHECK(drc > 0, toDel[i]);
        CHECK(IsAVLBalanced(t.Root), "unbalanced after delete");
        CHECK(FindAVLNode(t.Root, del) == NULL, "deleted node still found");
    }
    CHECK(CountAVLNodes(t.Root) == n - 5, "node count mismatch after delete");

    ItemType find;
    strcpy(find.Vocabulary, "lemon");
    CHECK(FindAVLNode(t.Root, find) != NULL, "lemon not found");

    int prefixCount = 0;
    SearchByPrefix(t.Root, "pa", prefixCount);
    CHECK(prefixCount == 1, "prefix count for 'pa' should be 1");

    DeleteAVLTree(t.Root);
    CHECK(t.Root == NULL, "tree root should be NULL after free");
    printf("AVL_SELF_CHECK_OK (inserted=%d, deleted=5, balanced=1)\n", n);
    return 0;
}

int main(int argc, char* argv[]) {
    if (argc > 1 && strcmp(argv[1], "--test") == 0) {
        return RunSelfCheck();
    }

    EnableAnsiColors();
    AVLTree avl;
    InitAVLTree(avl);
    int countWord = 0;
    LoadDictionary(DIC_FILE, avl, countWord);

    int choice = -1;
    ItemType x;
    do {
        ShowMenu(countWord, GetAVLHeight(avl.Root));
        printf("Chon chuc nang: ");
        choice = ReadMenuChoice();

        switch (choice) {
        case 1: {
            int trunc = 0;
            printf("Nhap tu tieng Anh can tra: ");
            ReadLineTrimmed(x.Vocabulary, sizeof(x.Vocabulary), &trunc);
            if (!ValidateField(x.Vocabulary, "Tu vung", trunc)) break;
            AVLNode* found = FindAVLNode(avl.Root, x);
            if (found)
                printf("\x1b[92m[TIM THAY]\x1b[0m \x1b[96m%s\x1b[0m : %s\n", found->Info.Vocabulary, found->Info.Meaning);
            else
                printf("\x1b[93m[KHONG TIM THAY]\x1b[0m Tu '%s' chua co trong tu dien.\n", x.Vocabulary);
            break;
        }
        case 2: {
            int truncV = 0, truncM = 0;
            printf("Nhap tu tieng Anh: ");
            ReadLineTrimmed(x.Vocabulary, sizeof(x.Vocabulary), &truncV);
            if (!ValidateField(x.Vocabulary, "Tu tieng Anh", truncV)) break;
            if (FindAVLNode(avl.Root, x) != NULL) {
                printf("\x1b[93m[CANH BAO]\x1b[0m Tu '%s' da ton tai! Hay dung muc 5 de cap nhat nghia.\n", x.Vocabulary);
                break;
            }
            printf("Nhap nghia tieng Viet: ");
            ReadLineTrimmed(x.Meaning, sizeof(x.Meaning), &truncM);
            if (!ValidateField(x.Meaning, "Nghia tieng Viet", truncM)) break;
            AVLNode* node = CreateAVLNode(x);
            if (node && InsertAVLNode(avl.Root, node) > 0) {
                if (WriteAddDictionary(DIC_FILE, x)) {
                    countWord++;
                    printf("\x1b[92m[THANH CONG]\x1b[0m Da them '%s' vao cay AVL va luu file.\n", x.Vocabulary);
                }
            }
            break;
        }
        case 3: {
            int trunc = 0;
            printf("Nhap tu can xoa: ");
            ReadLineTrimmed(x.Vocabulary, sizeof(x.Vocabulary), &trunc);
            if (!ValidateField(x.Vocabulary, "Tu vung", trunc)) break;
            AVLNode* target = FindAVLNode(avl.Root, x);
            if (!target) {
                printf("\x1b[93m[CANH BAO]\x1b[0m Khong tim thay tu '%s' de xoa.\n", x.Vocabulary);
                break;
            }
            printf("Se xoa: \x1b[96m%s\x1b[0m : %s\n", target->Info.Vocabulary, target->Info.Meaning);
            if (!ConfirmYN("Ban chac chan muon xoa tu nay?")) {
                printf("\x1b[93m[HUY]\x1b[0m Da giu nguyen du lieu.\n");
                break;
            }
            DeleteAVLNode(avl.Root, x);
            WriteDictionary(DIC_FILE, avl);
            countWord = CountAVLNodes(avl.Root);
            printf("\x1b[92m[THANH CONG]\x1b[0m Da xoa tu '%s'.\n", x.Vocabulary);
            break;
        }
        case 4:
            if (!avl.Root) {
                printf("\x1b[93m[TRONG]\x1b[0m Cay AVL chua co du lieu.\n");
            } else {
                printf("\n\x1b[96m--- CAU TRUC CAY AVL ([BalanceFactor | Height]) ---\x1b[0m\n");
                ShowAVLTree(avl.Root, 0);
                printf("\x1b[92mCan bang AVL:\x1b[0m %s | Tong so tu: %d\n",
                       IsAVLBalanced(avl.Root) ? "HOP LE" : "LOI", countWord);
            }
            break;
        case 5: {
            int truncV = 0, truncM = 0;
            printf("Nhap tu can cap nhat nghia: ");
            ReadLineTrimmed(x.Vocabulary, sizeof(x.Vocabulary), &truncV);
            if (!ValidateField(x.Vocabulary, "Tu vung", truncV)) break;
            AVLNode* node = FindAVLNode(avl.Root, x);
            if (!node) {
                printf("\x1b[93m[CANH BAO]\x1b[0m Tu '%s' khong ton tai.\n", x.Vocabulary);
                break;
            }
            printf("Nghia hien tai: %s\n", node->Info.Meaning);
            printf("Nhap nghia moi: ");
            ReadLineTrimmed(x.Meaning, sizeof(x.Meaning), &truncM);
            if (!ValidateField(x.Meaning, "Nghia moi", truncM)) break;
            strncpy(node->Info.Meaning, x.Meaning, MEANING_MAX - 1);
            node->Info.Meaning[MEANING_MAX - 1] = '\0';
            if (WriteDictionary(DIC_FILE, avl))
                printf("\x1b[92m[THANH CONG]\x1b[0m Da cap nhat nghia cho '%s'.\n", node->Info.Vocabulary);
            break;
        }
        case 6: {
            char prefix[VOCAB_MAX];
            printf("Nhap tien to can tim: ");
            ReadLineTrimmed(prefix, sizeof(prefix), NULL);
            if (prefix[0] == '\0') {
                printf("\x1b[91m[LOI]\x1b[0m Tien to khong duoc de trong!\n");
                break;
            }
            int foundCount = 0;
            SearchByPrefix(avl.Root, prefix, foundCount);
            if (foundCount == 0)
                printf("\x1b[93m[KHONG TIM THAY]\x1b[0m Khong co tu nao bat dau bang '%s'.\n", prefix);
            else
                printf("\x1b[92m=> Tim thay %d tu khop.\x1b[0m\n", foundCount);
            break;
        }
        case 0:
            DeleteAVLTree(avl.Root);
            printf("\x1b[92mTam biet! Da giai phong toan bo bo nho cay AVL.\x1b[0m\n");
            break;
        default:
            printf("\x1b[91m[LOI]\x1b[0m Lua chon khong hop le! Vui long nhap so tu 0 den 6.\n");
            break;
        }
    } while (choice != 0);

    return 0;
}
