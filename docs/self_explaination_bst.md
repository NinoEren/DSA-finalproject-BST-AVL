# Self-Explanation — Yêu cầu 1: BST

* **Làm gì:** Cài đặt `BST` (`src/bst/bst.h`, `src/bst/bst.cpp`) hoàn toàn dạng lặp cho `insert`, `erase` (đủ 3 trường hợp: lá, 1 con, 2 con dùng `successor`), `search`, `inorder` (duyệt trung tố bằng `std::vector` làm stack tường minh), `size` và `clear` (dùng vòng lặp xoay cây trái/phải để giải phóng bộ nhớ không dùng đệ quy), giữ copy constructor và copy assignment ở trạng thái `delete`. Quy ước: khoá `int`, bỏ qua khoá trùng (`insert` trả `false`, cây không đổi).
* **Vì sao đúng:** Mọi thao tác đều duy trì thứ tự khoá của cây tìm kiếm nhị phân (trái `<` nút `<` phải) và cập nhật `size_` chính xác sau mỗi lần thêm/xoá hợp lệ. Toàn bộ thao tác và `clear()` đều chạy dạng lặp ($O(1)$ stack khung hàm C++), nên tránh được tràn stack khi cây suy biến sâu.
* **Tự làm vs. Hỗ trợ AI:** Tự cài đặt `bst.h` và `bst.cpp` theo quy ước nhóm; có dùng Claude để hỗ trợ tạo `src/gen.h` (dãy zig-zag và hoán vị ngẫu nhiên), `src/check.h` (kiểm thứ tự BST, `size`, duyệt postorder và tính lại chiều cao từng nút), `tests/test_oracle.cpp` và `tests/test_avl_invariant.cpp` (đã tự rà soát, chỉnh sửa tên file/đường dẫn/thư viện và chạy kiểm chứng). Mọi mục dùng AI đã ghi vào `AI_usage_log.md` để đối chiếu commit.
* **Bằng chứng:** Qua `test_oracle.exe` trên cả `BST` và `AVL` (`10 seed x 2 khoang khoa x 20000 thao tac`):
  * `insert moi/trung`: `94450/105869`
  * `erase trung/hut`: `63702/56090`
  * `search thay/hut`: `42362/37527`