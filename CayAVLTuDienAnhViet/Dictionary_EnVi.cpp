#include <stdio.h>
#include <conio.h>
#include <string.h>
#include "AVL_Tree.h"
#include "Dictionary.h"

#define fioName "dic.txt"

void ShowMenu()
{
    printf("\n************************************");
    printf("\n*       MENU TU DIEN ANH - VIET    *");
    printf("\n*----------------------------------*");
    printf("\n* 1. Tra nghia cua mot tu          *");
    printf("\n* 2. Them mot tu moi               *");
    printf("\n* 3. Xoa mot tu                    *");
    printf("\n* 4. Xuat noi dung tu dien         *");
    printf("\n* 0. Thoat chuong trinh            *");
    printf("\n************************************\n");
}

void main()
{
    int ChonChucNang = 0, CountWord = 0, Flag = 0;
    AVLNode* p;
    ItemType x;
    AVLTree avl;

    InitAVLTree(avl); // Khởi tạo cây AVL rỗng
    LoadDictionary((char*)fioName, avl, CountWord); // Load từ điển từ file

    do
    {
        ShowMenu();
        printf("\nBan hay chon mot chuc nang: ");
        scanf("%d", &ChonChucNang);
        while (getchar() != '\n'); // Xóa bộ đệm

        switch (ChonChucNang)
        {
        case 1: // Tra nghĩa của từ
            printf("\nNhap tu can tra: ");
            gets_s(x.Vocabulary, sizeof(x.Vocabulary));
            p = FindAVLNode(avl.Root, x);
            if (p)
                printf("-> Nghia cua tu '%s': %s\n", x.Vocabulary, p->Info.Meaning);
            else
                printf("-> Khong tim thay tu '%s' trong tu dien.\n", x.Vocabulary);
            break;

        case 2: // Thêm từ
            printf("\nNhap tu tieng Anh: ");
            gets_s(x.Vocabulary, sizeof(x.Vocabulary));
            printf("Nhap nghia tieng Viet: ");
            gets_s(x.Meaning, sizeof(x.Meaning));

            if (FindAVLNode(avl.Root, x) != NULL)
            {
                printf("-> Tu nay da ton tai trong tu dien!\n");
            }
            else
            {
                p = CreateAVLNode(x);
                InsertAVLNode(avl.Root, p);
                WriteAddDictionary((char*)fioName, x);
                ++CountWord;
                printf("-> Da them tu thanh cong.\n");
            }
            break;

        case 3: // Xóa từ
            printf("\nNhap tu can xoa: ");
            gets_s(x.Vocabulary, sizeof(x.Vocabulary));
            if (FindAVLNode(avl.Root, x) == NULL)
            {
                printf("-> Tu nay khong ton tai trong tu dien!\n");
            }
            else
            {
                DeleteAVLNode(avl.Root, x);
                WriteDictionary((char*)fioName, avl); // Ghi lại toàn bộ file
                --CountWord;
                printf("-> Da xoa tu thanh cong.\n");
            }
            break;

        case 4: // Xuất từ điển ra màn hình
            Flag = 0;
            ShowAVLTree(avl.Root, 1, Flag);
            if (Flag) printf("}");
            printf("\n=> Tu dien hien co %d tu.\n", CountWord);
            break;

        case 0:
            printf("\n-> Tam biet!\n");
            DeleteAVLTree(avl.Root);
            break;

        default:
            printf("\n-> Lua chon khong hop le. Vui long chon lai.\n");
            break;
        }

        if (ChonChucNang != 0)
        {
            printf("\nNhan phim bat ky de tiep tuc...");
            _getch();
        }

    } while (ChonChucNang != 0);
}
