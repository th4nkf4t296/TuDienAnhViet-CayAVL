# Từ Điển Anh–Việt ứng dụng Cây AVL (C++)

Đồ án học phần **Cấu trúc Dữ liệu & Giải thuật** — HUIT.

## Nâng cấp v2 (Chuẩn kỹ sư & Ràng buộc chặt)
- **Sửa lỗi cân bằng gốc** trong `InsertAVLNode` (trả về chiều cao đúng sau xoay LL/RR/LR/RL).
- **An toàn bộ nhớ & nhập liệu:** thay `strcpy`/`gets_s`/`scanf` bằng `ReadLineTrimmed`/`ReadMenuChoice`, mở rộng buffer `Vocabulary[64]`/`Meaning[160]`.
- **Ràng buộc & cảnh báo:** cấm rỗng, cấm dấu `:` (bảo vệ định dạng `dic.txt`), cảnh báo khi cắt chuỗi, xác nhận `(Y/N)` trước khi xóa.
- **Tính năng mới:** Cập nhật nghĩa từ (`5`), tìm kiếm theo tiền tố (`6`), màu console ANSI (`[BalanceFactor | Height]`) và cờ tự kiểm thử `--test` (`AVL_SELF_CHECK_OK`).