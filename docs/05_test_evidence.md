# Test evidence

Môi trường: máy Lenovo LOQ 15ARP9. Test chạy trên Windows dùng g++ 14.2.0 (MSYS2 ucrt64); các log trong `tests/output/` (stack 512 KB, edge, oracle, invariant) chạy trên GitHub Codespaces (Ubuntu 24.04, g++ 13.3.0), commit `cf89c0a`.
Mọi test được build **không có `NDEBUG`** (assert bật); file test có `#ifdef NDEBUG #error`.

## 1. Ví dụ nhỏ (A1, A3, A5, A8)

`tests/test_handtrace.cpp` in cây dạng ngoặc lồng sau từng bước và kiểm `checkInvariant`.

```text
== A1 ==
insert 10: 10
insert 20: 10(.,20)
insert 30: 20(10,30)
== A3 ==
insert 30: 30
insert 10: 30(10,.)
insert 20: 20(10,30)
== A5 ==
insert 10: 10
insert 20: 10(.,20)
insert 30: 20(10,30)
insert 40: 20(10,30(.,40))
insert 50: 20(10,40(30,50))
insert 25: 30(20(10,25),40(.,50))
== A8 ==
insert 20: 20
insert 10: 20(10,.)
insert 30: 20(10,30)
insert 5: 20(10(5,.),30)
insert 15: 20(10(5,15),30)
erase 30: 10(5,20(15,.))
```

Ảnh và bảng tính tay **chưa có trong repo**, nên báo cáo này không kèm đối chiếu với bản tính tay.

## 2. Quy mô lớn (n = 100.000) và giới hạn stack 512 KB

Chạy trên Linux, g++ 13.3.0, `ulimit -s 512`, mã nguồn ở commit `9e0c3c9` (log do Claude chạy).

| Chương trình | Nội dung | Kết quả | Log |
|---|---|---|---|
| `test_utils` | treeStats trên chuỗi 100.000 nút | exit=0 | `tests/output/utils_stack_512kb.txt` |
| `bench` | BST và AVL, 10 seed ngẫu nhiên và dữ liệu sắp xếp | exit=0; chiều cao, độ sâu, số xoay khớp `results.csv` 66/66 hàng | `tests/output/bench_stack_512kb.txt` |
| `test_bst` | gồm chuỗi n = 10.000 | exit=0 | `tests/output/bst_stack_512kb.txt` |

`test_avl_large` (mới): chèn rồi xoá hết 100.000 khoá, kiểm bất biến AVL mỗi 1.000 thao tác và cuối mỗi pha, 202 lần kiểm đều đúng (`tests/output/test_avl_large.txt`).

Chưa kiểm ở n = 100.000: `erase` và `inorder` của BST trên cây suy biến.

## 3. Test edge case

- `tests/test_edge.cpp`, chạy cho cả BST và AVL: cây rỗng (tìm, xoá khoá không có), một phần tử, chèn trùng 100 lần (size = 1), dãy giảm dần 100→1, xoá khoá không tồn tại, xoá hết cây rồi chèn lại (cây 2 phần tử), và **vét cạn mọi hoán vị n ≤ 8** (chèn rồi xoá từng khoá, kiểm bất biến sau mỗi bước).
- Lệnh: `g++ -std=c++17 -O2 -g -Wall -Wextra -Isrc tests/test_edge.cpp src/bst/bst.cpp -o build/test_edge && ./build/test_edge`
- Output (Codespaces, commit `cf89c0a`, log `tests/output/test_edge.txt`):

```text
=== test_edge, commit cf89c0a ===
test_edge: OK
exit=0
```

## 4. Đối chứng với `std::set` (oracle)

- `tests/test_oracle.cpp`: cùng dãy thao tác ngẫu nhiên chạy trên cây và trên `std::set`; so kết quả `bool` của `insert`/`erase`/`search`, `size` và toàn bộ `inorder`, cho cả BST và AVL.
- Cấu hình: 10 seed × 2 khoảng khoá (100 và 5.000) × 20.000 thao tác. Khoảng khoá nhỏ để có nhiều khoá trùng và xoá hụt.
- Lệnh: `g++ -std=c++17 -O2 -g -Wall -Wextra -Isrc tests/test_oracle.cpp src/bst/bst.cpp -o build/test_oracle && ./build/test_oracle` (log `tests/output/test_oracle.txt`, commit `9e0c3c9`, `exit=0`).
- Output (chạy trên máy nhóm):

```text
BST: OK (10 seed x 2 khoang khoa x 20000 thao tac)
  insert moi/trung : 94450/105869
  erase trung/hut  : 63702/56090
  search thay/hut  : 42362/37527
AVL: OK (10 seed x 2 khoang khoa x 20000 thao tac)
  insert moi/trung : 94450/105869
  erase trung/hut  : 63702/56090
  search thay/hut  : 42362/37527
```

- Thống kê của BST và AVL giống hệt nhau vì hai cây chạy cùng seed và cùng dãy thao tác, còn kết quả `bool` đúng/sai do `std::set` quyết định. Các số này cho thấy test thật sự chạm tới nhiều khoá trùng (105.869 lần chèn trùng) và xoá hụt (56.090 lần).

## 5. Bất biến AVL (`test_avl_invariant`)

- `tests/test_avl_invariant.cpp`: ≥ 10⁴ thao tác ngẫu nhiên xen kẽ insert/erase, `checkInvariant` (độc lập với code AVL) sau **mỗi** thao tác, ghi số xoay lớn nhất trong một lần erase.
- Kết quả chạy trên máy nhóm: 10 seed đều `OK`, tổng 420.000 thao tác; số xoay lớn nhất trong một lần erase = **3** (> 1, thoả tiêu chí), trong một lần insert = **1** (đúng lý thuyết; LR/RL tính một ca).
- Lệnh: `g++ -std=c++17 -O2 -g -Wall -Wextra -Isrc tests/test_avl_invariant.cpp -o build/test_avl_invariant && ./build/test_avl_invariant`
- Log: `tests/output/codespace_avl_invariant.txt` (Codespaces, commit `cf89c0a`, `exit=0`).

```text
=== test_avl_invariant, commit cf89c0a ===
seed 0: OK, max xoay/erase = 3, max xoay/insert = 1
seed 1: OK, max xoay/erase = 3, max xoay/insert = 1
seed 2: OK, max xoay/erase = 3, max xoay/insert = 1
seed 3: OK, max xoay/erase = 3, max xoay/insert = 1
seed 4: OK, max xoay/erase = 3, max xoay/insert = 1
seed 5: OK, max xoay/erase = 3, max xoay/insert = 1
seed 6: OK, max xoay/erase = 3, max xoay/insert = 1
seed 7: OK, max xoay/erase = 3, max xoay/insert = 1
seed 8: OK, max xoay/erase = 3, max xoay/insert = 1
seed 9: OK, max xoay/erase = 3, max xoay/insert = 1
TONG: 420000 thao tac, invariant dung sau moi thao tac
max xoay trong mot lan erase = 3
max xoay trong mot lan insert = 1
exit=0
```

## 6. Tổng hợp

`ctest` trên bản build sạch (Windows, g++ 15.2.0): 7/7 pass (`tests/output/ctest.txt`), chạy trước khi thêm `test_avl_large`.

Cả 8 test (gồm `test_avl_large`) cũng pass khi build với AddressSanitizer và UndefinedBehaviorSanitizer trên Linux, g++ 13.3.0 (`tests/output/sanitizers.txt`).

## 7. Hạn chế của bằng chứng

Ở n = 100.000 bất biến AVL chỉ kiểm định kỳ, không phải sau mỗi thao tác. Chưa có đối chiếu với bản tính tay.

