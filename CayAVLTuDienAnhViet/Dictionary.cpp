#define _CRT_SECURE_NO_WARNINGS
#include "Dictionary.h"
#include <ctype.h>

static void TrimInPlace(char* s) {
    size_t len = strlen(s);
    while (len > 0 && isspace((unsigned char)s[len - 1])) s[--len] = '\0';
    char* start = s;
    while (*start && isspace((unsigned char)*start)) start++;
    if (start != s) memmove(s, start, strlen(start) + 1);
}

void LoadDictionary(const char* filename, AVLTree& avl, int& countWord) {
    countWord = 0;
    FILE* fio = fopen(filename, "rt");
    if (!fio) {
        printf("\x1b[93m[CANH BAO]\x1b[0m Chua tim thay file '%s'. Tu dien se khoi tao rong.\n", filename);
        return;
    }

    char line[512];
    int skipped = 0;
    while (fgets(line, sizeof(line), fio) != NULL) {
        char* sep = strchr(line, ':');
        if (!sep) {
            TrimInPlace(line);
            if (line[0] != '\0') skipped++;
            continue;
        }
        *sep = '\0';
        char* vocab = line;
        char* meaning = sep + 1;
        TrimInPlace(vocab);
        TrimInPlace(meaning);

        if (vocab[0] == '\0' || meaning[0] == '\0') { skipped++; continue; }

        ItemType item;
        strncpy(item.Vocabulary, vocab, VOCAB_MAX - 1);
        item.Vocabulary[VOCAB_MAX - 1] = '\0';
        strncpy(item.Meaning, meaning, MEANING_MAX - 1);
        item.Meaning[MEANING_MAX - 1] = '\0';

        AVLNode* p = CreateAVLNode(item);
        if (p && InsertAVLNode(avl.Root, p) > 0) {
            countWord++;
        } else if (p) {
            delete p; // bo qua tu trung trong file
        }
    }
    fclose(fio);

    if (skipped > 0) {
        printf("\x1b[93m[CANH BAO]\x1b[0m Da bo qua %d dong sai dinh dang trong '%s'.\n", skipped, filename);
    }
}

void WriteInformationAVLNode(FILE* fio, ItemType x) {
    fprintf(fio, "%s: %s\n", x.Vocabulary, x.Meaning);
}

void WriteAVLTree(FILE* fio, AVLNode* T) {
    if (!T) return;
    WriteInformationAVLNode(fio, T->Info);
    WriteAVLTree(fio, T->Left);
    WriteAVLTree(fio, T->Right);
}

int WriteDictionary(const char* fileName, AVLTree avl) {
    FILE* fio = fopen(fileName, "wt");
    if (!fio) {
        printf("\x1b[91m[LOI]\x1b[0m Khong the mo file '%s' de ghi!\n", fileName);
        return 0;
    }
    WriteAVLTree(fio, avl.Root);
    fclose(fio);
    return 1;
}

int WriteAddDictionary(const char* fileName, ItemType x) {
    FILE* fio = fopen(fileName, "at");
    if (!fio) {
        printf("\x1b[91m[LOI]\x1b[0m Khong the mo file '%s' de ghi them!\n", fileName);
        return 0;
    }
    WriteInformationAVLNode(fio, x);
    fclose(fio);
    return 1;
}
