# Test evidence

Môi trường: máy Lenovo LOQ 15ARP9. Test chạy trên Windows dùng g++ 14.2.0 (MSYS2 ucrt64); các log trong `tests/output/` (stack 512 KB, edge, oracle, invariant) chạy trên GitHub Codespaces (Ubuntu 24.04, g++ 13.3.0), commit `cf89c0a`.
Mọi test được build **không có `NDEBUG`** (assert bật); file test có `#ifdef NDEBUG #error`.

## 1. Ví dụ nhỏ tính tay (A1–A8)

- **Bản tính tay**: `docs/handtrace/handtrace.md` (bảng từng bước) và ảnh bản vẽ `evidence/handtrace/A1.jpg … A8.jpg` `[xác nhận ảnh đã có]`.
- **Output chương trình**: `tests/test_handtrace.cpp`, in cây dạng ngoặc lồng sau từng bước.
- Lệnh (từ thư mục gốc repo):
  `g++ -std=c++17 -O1 -g -Wall -Wextra -Isrc tests\test_handtrace.cpp -o tests\test_handtrace.exe`
  rồi chạy `tests\test_handtrace.exe`; mã thoát `0` (`checkInvariant` đúng sau mỗi bước).
- Output (chạy trên máy nhóm):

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

- Đối chiếu: các cây ở từng bước của A1, A3, A5, A8 trùng với bảng tính tay trong `handtrace.md` (A5 xoay RR tại 10, RR tại 30, RL tại 20; A8 xoá 30 dùng xoay đơn do con có bf = 0). `[Điền bảng đối chiếu cuối handtrace.md và ghi nếu có chỗ lệch.]`

Cây cuối mong đợi (để so với output thật): A1–A4 `20(10,30)`; A5 `30(20(10,25),40(.,50))`; A6 `30(20(10,.),40(35,50))`; A7 `7(2(1,4),11(10,15))`; A8 `10(5,20(15,.))`.
Lưu ý: `test_handtrace.cpp` in từng bước cho A1, A3, A5, A8. A2, A4, A6, A7 chỉ được đối chiếu bằng bản vẽ tay (xem mục Đánh giá).

## 2. Test quy mô lớn (n = 100.000) và kiểm tra stack

Chạy trên GitHub Codespaces (Linux, g++ 13.3.0, commit `cf89c0a`) vì Windows không có `ulimit -s`. Build bằng `g++ -std=c++17 -O2 -g -Isrc ...`. Với `bench`, build thêm `-DNDEBUG` (đây là chương trình đo, không phải test có assert). Mỗi lần chạy giới hạn stack bằng `( ulimit -s 512; ./chuong_trinh )`, tức 512 KB.

| Chương trình | Nội dung ở n lớn | Kết quả | Log |
|---|---|---|---|
| `test_utils` | `treeStats` trên chuỗi 100.000 nút dựng tay (dạng BST sắp xếp), kiểm chiều cao = n và tổng độ sâu = n(n+1)/2, rồi giải phóng cây bằng vòng lặp | `OK`, `exit=0` | `tests/output/utils_stack_512kb.txt` |
| `bench` | Với n = 100.000: BST và AVL × (10 seed ngẫu nhiên, 1 lượt sắp xếp), tức 22 lần chạy; mỗi lần chèn 100.000 khoá, tìm lại từng khoá (kiểm tìm thấy đủ), gọi `treeStats`, rồi huỷ cây | Cả 22 lần chạy xong, `exit=0` | `tests/output/bench_stack_512kb.txt` |
| `test_bst` | Test BST thông thường (cây nhỏ) | `OK`, `exit=0` | `tests/output/bst_stack_512kb.txt` |

Ý nghĩa: với dữ liệu sắp xếp, BST thành chuỗi sâu 100.000 tầng. `insert`, `search`, `treeStats` và huỷ cây của BST đều chạy được với stack 512 KB, nên không dùng đệ quy theo chiều sâu cây. AVL luôn thấp (cao 17–20 ở n = 100.000) nên đệ quy của AVL không có nguy cơ tràn stack.

Chưa kiểm ở n = 100.000: `erase` và `inorder` của BST trên cây suy biến, và bất biến AVL (`checkInvariant` chỉ chạy ở cây nhỏ trong `test_avl_invariant`). Điều này được nêu trong phần Đánh giá.

Output của `bench` dưới 512 KB (trích phần n = 100.000, đây là dòng tiến độ do chương trình in ra):

```text
BST random n=100000 seed=0
AVL random n=100000 seed=0
...
BST random n=100000 seed=9
AVL random n=100000 seed=9
BST sorted n=100000 seed=0
AVL sorted n=100000 seed=0
exit=0
```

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
- Lệnh: `g++ -std=c++17 -O2 -g -Wall -Wextra -Isrc tests/test_oracle.cpp src/bst/bst.cpp -o build/test_oracle && ./build/test_oracle` (log `tests/output/test_oracle.txt`, commit `cf89c0a`, `exit=0`).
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
- Log: `tests/output/test_avl_invariant.txt` (Codespaces, commit `cf89c0a`, `exit=0`).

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

## 6. Tổng hợp bằng `ctest`

Lệnh: `ctest --test-dir build -C Debug --output-on-failure` (trên Windows/MSVC cần `-C Debug`).
Kết quả `ctest` của Lộc (`tests/output/ctest.txt`, lần đầu): 6/6 test qua, 9,02 s (`test_avl_invariant`, `test_avl_node`, `test_bst`, `test_handtrace`, `test_oracle`, `test_utils`). File này đã được cập nhật trong repo sau khi thêm `test_edge`; `[ghi x/7 test qua theo nội dung tests/output/ctest.txt hiện tại]`.

## 7. Hạn chế của bằng chứng

Xem mục "Đánh giá trung thực và hạn chế": bất biến chỉ kiểm sau mỗi thao tác ở n nhỏ; chưa chạy ASan/UBSan (các test chỉ chạy với `assert` bật).
