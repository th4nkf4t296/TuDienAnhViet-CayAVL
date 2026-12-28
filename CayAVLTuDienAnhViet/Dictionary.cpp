#ifndef _DICTIONARY_CPP
#define _DICTIONARY_CPP

#include "Dictionary.h"

// Hàm đọc từ điển từ file vào cây AVL
void LoadDictionary(char* filename, AVLTree& avl, int& countWord)
{
    ItemType in_word;
    char strLine[255], temp[100];

    FILE* fio = fopen(filename, "rt");
    if (!fio) {
        printf("Error loading file!\n");
        return;
    }

    countWord = 0;
    while (fgets(strLine, 255, fio) != NULL)
    {
        // Tìm vị trí ký tự ':' để tách từ và nghĩa
        char* pdest = strstr(strLine, ":");
        if (pdest == NULL) continue; // Bỏ qua dòng không đúng định dạng

        int pos = (int)(pdest - strLine);

        StringExtract(strLine, 0, pos, temp); // tách từ tiếng Anh
        strcpy(in_word.Vocabulary, temp);

        StringExtract(strLine, pos + 2, strlen(strLine) - pos - 3, temp); // tách nghĩa (bỏ '\n')
        strcpy(in_word.Meaning, temp);

        AVLNode* p = CreateAVLNode(in_word);
        InsertAVLNode(avl.Root, p);
        countWord++;
    }

    fclose(fio);
}

// Ghi thông tin của một nút ra file
void WriteInformationAVLNode(FILE* fio, ItemType x)
{
    fprintf(fio, "%s: %s\n", x.Vocabulary, x.Meaning);
}
void WriteAVLTree(FILE* fio, AVLNode* T)
{
    if (!T) return;
    WriteInformationAVLNode(fio, T->Info);
    WriteAVLTree(fio, T->Left);
    WriteAVLTree(fio, T->Right);
}
// Ghi toàn bộ từ điển ra file (ghi đè file cũ)
void WriteDictionary(char* fileName, AVLTree avl)
{
    FILE* fio = fopen(fileName, "wt");
    if (!fio)
    {
        printf("Error: cannot open file to write!\n");
        return;
    }
    WriteAVLTree(fio, avl.Root);
    fclose(fio);
    printf("\nInput and write success to file!\n");
}
// Ghi thêm một từ mới vào cuối file từ điển (append)
void WriteAddDictionary(char* fileName, ItemType x)
{
    FILE* fio = fopen(fileName, "a");
    if (!fio)
    {
        printf("Error: cannot open file to append!\n");
        return;
    }
    WriteInformationAVLNode(fio, x);
    fclose(fio);
    printf("\nInput and write success to file!\n");
}
#endif