
#include <string.h>

// So sánh hai chuỗi, trả về:
// -1 nếu str1 < str2
//  0 nếu str1 == str2
//  1 nếu str1 > str2
int StringCompare(char str1[], char str2[]);

// Trích xuất chuỗi con từ chuỗi str, bắt đầu từ vị trí pos (0-based), độ dài len ký tự
// Kết quả lưu vào strkq
void StringExtract(char str[], int pos, int len, char strkq[]);
