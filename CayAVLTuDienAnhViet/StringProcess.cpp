#include "StringProcess.h"

// So sánh hai chuỗi
int StringCompare(char str1[], char str2[])
{
    int i = 0, j = 0;
    while (str1[i] != '\0' && str2[j] != '\0') {
        if (str1[i] > str2[j])
            return 1;  // str1 > str2
        if (str1[i] < str2[j])
            return -1; // str1 < str2
        i++;
        j++;
    }

    // Nếu một trong hai chuỗi còn ký tự chưa duyệt
    if (str1[i] != '\0')
        return 1;  // str1 dài hơn → lớn hơn
    if (str2[j] != '\0')
        return -1; // str2 dài hơn → lớn hơn
    return 0;       // Hai chuỗi bằng nhau
}

// Trích chuỗi con từ str, bắt đầu tại pos, độ dài len, kết quả lưu vào strkq
void StringExtract(char str[], int pos, int len, char strkq[])
{
    int j = 0;
    for (int i = pos; i < (pos + len) && str[i] != '\0'; i++) {
        strkq[j++] = str[i];
    }
    strkq[j] = '\0'; // Kết thúc chuỗi kết quả
}
