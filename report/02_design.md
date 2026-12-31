# Thiết kế

| Thành phần | File | Vai trò |
|---|---|---|
| BST | `src/bst/bst.h`, `bst.cpp` | insert, erase, search, inorder, clear (dạng lặp) |
| AVL | `src/avl/avl.h` | insert, erase đệ quy; search dạng lặp; 4 ca xoay |
| Đo cây | `src/utils.h` | treeStats: tính lại chiều cao và tổng độ sâu |
| Kiểm bất biến | `src/check.h` | thứ tự BST, size, cân bằng, height lưu trong nút |
| Dữ liệu và đo | `src/gen.h`, `src/bench.cpp` | sinh dãy khoá, xuất CSV |

## Quyết định chính

- **BST dạng lặp:** dữ liệu sắp xếp làm cây cao n, đệ quy có thể tràn stack.
- **AVL đệ quy:** chiều cao O(log n) nên stack nhỏ; cân bằng lại trên đường quay về. Mỗi nút lưu thêm `height`.
- **Xoá nút có hai con:** chép khoá successor lên rồi xoá successor.
- **Đo độc lập:** `treeStats` không đọc `height` của AVL, nên lỗi cập nhật height không làm sai số đo.

Quy ước chi tiết: `docs/design.md`.
