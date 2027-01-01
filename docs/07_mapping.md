# Yêu cầu đề bài và vị trí trong code

| Yêu cầu | Code | Kiểm thử / minh chứng |
|---|---|---|
| 1. BST insert, delete, search, in-order | `src/bst/bst.cpp`: insert (dòng 3), search (14), erase (23), inorder (46) | `tests/test_bst.cpp`, `test_oracle.cpp` |
| 2. AVL giữ cân bằng sau insert/delete | `src/avl/avl.h`: insert (29), erase (36), rebalance (102), rotateRight (79), rotateLeft (90) | `test_avl_invariant.cpp`, `test_avl_large.cpp` |
| 3. Dữ liệu ngẫu nhiên và sắp xếp, 1.000 / 10.000 / 100.000 | `src/gen.h`: genRandom, genAscending; `src/bench.cpp` (dòng 84–99) | `tests/output/results.csv` |
| 4. Đo chiều cao, độ sâu tìm kiếm TB | `src/utils.h`: treeStats (24) | `report/figures/table.md`, `height.png`, `avg_depth.png` |
| 5. Giải thích LL, RR, LR, RL kèm sơ đồ | `src/avl/avl.h`: rebalance (102) | `report/03_selfexp_req5.md`, `report/figures/rotations/` |
| Kiểm bất biến bằng assert | `src/check.h`: checkInvariant (27) | `tests/test_avl_invariant.cpp` |

# Liên hệ đề cương

| Chủ đề | Thể hiện trong đồ án |
|---|---|
| Cây BST: bất biến | Trái nhỏ hơn nút, phải lớn hơn nút; `check.h` kiểm bằng duyệt inorder tăng ngặt |
| Cây cân bằng AVL: chiều cao, hệ số cân bằng | bf = h(trái) − h(phải), mọi nút có \|bf\| ≤ 1 |
| Phép xoay | 4 ca LL, RR, LR, RL trong `rebalance` |
| Độ phức tạp | BST xấu nhất O(n); AVL tìm, chèn, xoá O(log n) |
| Đệ quy và ngăn xếp | AVL đệ quy; BST duyệt inorder bằng stack tường minh |
