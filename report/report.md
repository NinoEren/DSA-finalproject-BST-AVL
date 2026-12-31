---
title: "Binary Search Trees vs. Balanced Trees (AVL)"
subtitle: "Đồ án cuối kỳ — Cấu trúc dữ liệu và giải thuật (DASA240179E_01FIE)"
author: "Bùi Tấn Lộc (25110037) · Lê Tấn Phước (25110053) — GVHD: Huỳnh Xuân Phụng"
---

Repository: <https://github.com/NinoEren/DSA-finalproject-BST-AVL>

# Phát biểu lại bài toán

## Vấn đề
BST thường không tự cân bằng, hình dạng cây phụ thuộc thứ tự chèn. Với dữ liệu đã
sắp xếp, cây suy biến thành một chuỗi cao n, nên search, insert, delete tốn O(n).

## Mục tiêu
Cài đặt BST (insert, delete, search, duyệt trung tố) và cây AVL tự cân bằng bằng
phép xoay. So sánh thực nghiệm hai cây, đối chiếu với lý thuyết và giải thích vì sao
AVL giữ được chiều cao O(log n).

## Dữ liệu và đại lượng đo
- Dữ liệu: hoán vị ngẫu nhiên của 1..n (seed 0–9) và dãy 1..n tăng dần.
- Kích thước: n = 1.000, 10.000, 100.000.
- Đại lượng: chiều cao, độ sâu tìm kiếm trung bình, thời gian build và search.

## Phạm vi
Khoá kiểu int, khoá trùng bị bỏ qua. Thời gian đo trên một máy, chỉ dùng để tham khảo.
Độ sâu trung bình chỉ tính cho tìm kiếm thành công.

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

# Self-Explanation — Yêu cầu 1: BST

* **Làm gì:** Cài đặt `BST` (`src/bst/bst.h`, `src/bst/bst.cpp`) hoàn toàn dạng lặp cho `insert`, `erase` (đủ 3 trường hợp: lá, 1 con, 2 con dùng `successor`), `search`, `inorder` (duyệt trung tố bằng `std::vector` làm stack tường minh), `size` và `clear` (dùng vòng lặp xoay cây trái/phải để giải phóng bộ nhớ không dùng đệ quy), giữ copy constructor và copy assignment ở trạng thái `delete`. Quy ước: khoá `int`, bỏ qua khoá trùng (`insert` trả `false`, cây không đổi).
* **Vì sao đúng:** Mọi thao tác đều duy trì thứ tự khoá của cây tìm kiếm nhị phân (trái `<` nút `<` phải) và cập nhật `size_` chính xác sau mỗi lần thêm/xoá hợp lệ. Toàn bộ thao tác và `clear()` đều chạy dạng lặp ($O(1)$ stack khung hàm C++), nên tránh được tràn stack khi cây suy biến sâu.
* **Tự làm vs. Hỗ trợ AI:** Tự cài đặt `bst.h` và `bst.cpp` theo quy ước nhóm; có dùng Claude để hỗ trợ tạo `src/gen.h` (dãy zig-zag và hoán vị ngẫu nhiên), `src/check.h` (kiểm thứ tự BST, `size`, duyệt postorder và tính lại chiều cao từng nút), `tests/test_oracle.cpp` và `tests/test_avl_invariant.cpp` (đã tự rà soát, chỉnh sửa tên file/đường dẫn/thư viện và chạy kiểm chứng). Mọi mục dùng AI đã ghi vào `AI_usage_log.md` để đối chiếu commit.
* **Bằng chứng:** Qua `test_oracle.exe` trên cả `BST` và `AVL` (`10 seed x 2 khoang khoa x 20000 thao tac`):
  * `insert moi/trung`: `94450/105869`
  * `erase trung/hut`: `63702/56090`
  * `search thay/hut`: `42362/37527`

# Self-Explanation: Yêu cầu 2 (AVL)
## 1. Bất biến
Với mọi nút: |h(trái) - h(phải)| <= 1, đồng thời vẫn giữ thứ tự BST.
Số nút ít nhất của cây AVL cao h là N(h) = N(h-1) + N(h-2) + 1. Dãy này tăng theo hàm mũ (kiểu Fibonacci),
nên h = O(log n) (xấp xỉ tối đa 1,44 log2 n). Vì vậy search, insert, erase đều O(log n).

## 2. Bốn ca mất cân bằng (bf = h trái - h phải)
| Ca | Nút mất cân bằng | Nút con | Xử lý |
|----|------------------|---------|-------|
| LL | bf > 1  | con trái bf >= 0 | xoay phải |
| LR | bf > 1  | con trái bf < 0  | xoay trái con, rồi xoay phải |
| RR | bf < -1 | con phải bf <= 0 | xoay trái |
| RL | bf < -1 | con phải bf > 0  | xoay phải con, rồi xoay trái |

Phép xoay chỉ đổi vài con trỏ (O(1)) và giữ nguyên thứ tự inorder.

## 3. Thứ tự cập nhật height
Trong rotateRight(y), y trở thành con của x. Height của x phụ thuộc height của y,
nên phải cập nhật y trước, x sau. rotateLeft làm tương tự.

## 4. Insert và erase
Đệ quy đi xuống như BST, khi quay lại thì gọi rebalance ở từng tổ tiên.
- Insert: sau một ca cân bằng, cây con trở về chiều cao trước khi chèn, nên tối đa một ca.
- Erase: sau khi xoay, cây con có thể thấp đi 1, làm tổ tiên mất cân bằng tiếp, nên có thể xoay nhiều tầng.
- Nút có hai con: chép khoá successor (nhỏ nhất bên phải) lên, rồi xoá successor.

## 5. Ca bf của con bằng 0
Chỉ gặp khi erase. Dùng xoay đơn: cây cân bằng lại và chiều cao cây con không đổi.
Nếu xoay kép ở đây, cây có thể vẫn vi phạm bất biến.

## 6. Tự làm vs. AI
- AI (Claude) tạo khung `avl.h`; Lộc tự gõ thân hàm ở bước 1–4, có vẽ tay rotateRight trước.
- AI cho khung rỗng `printTree`; Lộc tự viết thân hàm.
- AI tạo khung `test_handtrace.cpp` (Claude, Gemini hỗ trợ hoàn thiện); Lộc sửa và chạy.
- Sơ đồ 4 ca xoay do script AI viết tạo ra; Lộc đối chiếu với `avl.h`.
- AI hỗ trợ sửa `search` của AVL; Lộc chạy kiểm tra.
- Chi tiết và link commit: `docs/AI_usage_log.md`.

## 7. Bằng chứng
- `test_avl_invariant`: 10 seed, tổng 420.000 thao tác, bất biến đúng sau mỗi thao tác.
  Số ca xoay tối đa: 1 mỗi lần insert, 3 mỗi lần erase.
- `test_handtrace`: chèn 10, 20, 30 cho `20(10,30)` (A1);
  chèn 30, 10, 20 cho `20(10,30)` (A3);
  A5 cho `30(20(10,25),40(.,50))`; A8 sau khi xoá 30 cho `10(5,20(15,.))`.
- `test_edge`: pass.

# Self-Explanation: Yêu cầu 3 và 4 (Phước)

## Yêu cầu 3: Dữ liệu ngẫu nhiên và dữ liệu sắp xếp (n = 1.000 / 10.000 / 100.000)

### Làm gì
- **Dữ liệu ngẫu nhiên**: một hoán vị ngẫu nhiên của 1..n, sinh bằng `mt19937_64` với 10 seed cố định (0–9). Mỗi seed cho một dãy khác nhau; seed được ghi vào CSV.
- **Dữ liệu sắp xếp**: dãy tăng dần 1..n.
- Cả hai loại được chèn vào BST và AVL ở ba kích thước n, tạo thành 4 tổ hợp (BST/AVL × ngẫu nhiên/sắp xếp) cho mỗi n.
- Bộ sinh dữ liệu nằm trong `src/gen.h` (ngoài hai loại trên còn có dãy giảm dần và zig-zag cho phần mở rộng).

### Vì sao đúng và vì sao chọn như vậy
- **Dùng hoán vị của 1..n** (không bốc số ngẫu nhiên có lặp) để mỗi khoá xuất hiện đúng một lần: khoá trùng bị bỏ qua nên nếu có lặp thì số khoá thật sẽ nhỏ hơn n và số liệu không so sánh được.
- **Dữ liệu sắp xếp** là ca xấu nhất của BST: mỗi khoá mới lớn hơn mọi khoá trước nên đều thành con phải, cây suy biến thành một chuỗi cao n. Đây cũng là ca AVL phải xoay nhiều nhất khi chèn, nên so sánh hai cây ở dữ liệu này cho thấy rõ tác dụng của việc cân bằng.
- **Dữ liệu ngẫu nhiên** mô phỏng trường hợp trung bình. Vì kết quả phụ thuộc vào thứ tự chèn, nên dùng **10 seed** và báo cáo trung bình ± độ lệch chuẩn thay vì một lần chạy.
- **Tự viết Fisher-Yates** thay cho `std::shuffle`: `mt19937_64` cho cùng dãy số trên mọi máy, còn `std::shuffle` được cài khác nhau giữa các thư viện chuẩn, nên tự viết giúp cùng seed ra cùng dữ liệu và người khác chạy lại được.
- Dữ liệu sắp xếp chỉ chạy một lượt vì không có tính ngẫu nhiên (kết quả giống nhau mỗi lần).

### Bằng chứng
- `src/gen.h` (commit [`454799c`](https://github.com/NinoEren/DSA-finalproject-BST-AVL/commit/454799cc1e95b241e44c6be5a19eca7422c690cf)).
- CSV thô `results.csv` (66 dòng số liệu), các cột `tree, dist, n, seed, height, avg_depth, build_ms, search_ms, rotations, commit, flags`. Mọi dòng được chạy ở commit `aac9bf2` với cờ `-O2 -DNDEBUG`, ghi rõ seed 0–9 cho dữ liệu ngẫu nhiên.
- Chưa có test riêng cho bộ sinh dữ liệu. Tính đúng của dữ liệu được kiểm gián tiếp: `bench.cpp` kiểm mọi khoá vừa chèn đều tìm thấy (`found == keys.size()`), và dữ liệu sắp xếp cho số đo trùng chính xác công thức.

### Tự làm / có hỗ trợ AI
- Có hỗ trợ AI (Claude): viết `gen.h` (dãy zig-zag và hoán vị ngẫu nhiên). Mình đã tự đọc `gen.h`.
- Mình tự: đọc `gen.h`, chạy kiểm thử quy mô lớn và đối chiếu số liệu với kỳ vọng.

---

## Yêu cầu 4: Đo chiều cao và độ sâu tìm kiếm trung bình

### Làm gì
- **Chiều cao**: số nút trên đường dài nhất từ gốc xuống lá (cây rỗng = 0, một nút = 1).
- **Độ sâu nút**: số nút trên đường từ gốc đến nút đó (gốc = 1), bằng số phép so sánh khi tìm thấy.
- **Độ sâu tìm kiếm trung bình** = `totalDepth / n`, tính cho tìm kiếm thành công, mỗi khoá đúng một lần. Tìm thất bại không được đo.
- Cả hai được tính bằng `treeStats` (`src/utils.h`), dạng lặp, dùng chung cho BST và AVL.

### Vì sao đúng
- **Đo lại từ cấu trúc cây, không dùng `height` lưu trong node AVL.** Nếu dùng giá trị đó thì phép đo phụ thuộc vào code AVL: khi `updateHeight` bị lỗi thì số đo cũng sai theo và không ai phát hiện. Tính lại độc lập từ cây giữ cho phép đo đáng tin.
- **Dạng lặp** vì BST dữ liệu sắp xếp sâu 100.000 tầng, đệ quy sẽ tràn stack.
- **Phân biệt chiều cao với độ sâu trung bình.** Công thức khoảng `2 ln n` của BST ngẫu nhiên là cho độ sâu *trung bình*. Chiều cao của BST ngẫu nhiên lớn hơn nhiều (khoảng `4,311·ln n`), nên không được so chiều cao đo được với `2 ln n`.
- **Đối chiếu với giá trị chính xác** ở dữ liệu sắp xếp: chiều cao BST bằng đúng n và độ sâu trung bình bằng đúng `(n+1)/2`. AVL cao đúng 10, 14, 17 ở dữ liệu sắp xếp (bằng ⌈log₂(n+1)⌉), không vượt cận `1,4405·log₂(n+2) − 0,3277` đã chứng minh.

### Kết quả đo
Nguồn: `report/figures/table.md` (tổng hợp từ CSV thô). Dữ liệu ngẫu nhiên là trung bình ± độ lệch chuẩn của 10 seed; dữ liệu sắp xếp chỉ chạy một lượt nên không có độ lệch chuẩn. Cột kỳ vọng lấy từ giá trị tham chiếu của đề (Mục 12 của kế hoạch).

| Cây | Dữ liệu | n | Chiều cao | Độ sâu TB | Kỳ vọng (cao; độ sâu TB) |
|---|---|---:|---:|---:|---|
| BST | ngẫu nhiên | 1.000 | 21,4 ± 1,58 | 11,74 ± 0,47 | 20–24; ≈ 12,0 |
| BST | ngẫu nhiên | 10.000 | 31,4 ± 3,24 | 16,53 ± 0,82 | 30–34; ≈ 16,6 |
| BST | ngẫu nhiên | 100.000 | 40,4 ± 2,37 | 21,07 ± 0,32 | 38–42; ≈ 21,2 |
| AVL | ngẫu nhiên | 1.000 | 12,0 ± 0,0 | 9,21 ± 0,03 | ≈ 12; ≈ 9,2 |
| AVL | ngẫu nhiên | 10.000 | 16,0 ± 0,0 | 12,57 ± 0,03 | ≈ 16; ≈ 12,6 |
| AVL | ngẫu nhiên | 100.000 | 20,0 ± 0,0 | 15,93 ± 0,02 | ≈ 20; ≈ 15,9 |
| BST | sắp xếp | 1.000 | 1.000 | 500,5 | n; (n+1)/2 = 500,5 |
| BST | sắp xếp | 10.000 | 10.000 | 5.000,5 | n; (n+1)/2 = 5.000,5 |
| BST | sắp xếp | 100.000 | 100.000 | 50.000,5 | n; (n+1)/2 = 50.000,5 |
| AVL | sắp xếp | 1.000 | 10 | 8,99 | 10; ≈ 9,0 |
| AVL | sắp xếp | 10.000 | 14 | 12,36 | 14; ≈ 12,4 |
| AVL | sắp xếp | 100.000 | 17 | 15,69 | 17; ≈ 15,7 |

### Nhận xét
- **BST sắp xếp khớp chính xác** công thức: chiều cao bằng n và độ sâu TB bằng (n+1)/2 ở cả ba giá trị n. Điều này đúng vì cây suy biến thành một chuỗi.
- **AVL sắp xếp** cho chiều cao 10, 14, 17, đúng bằng ⌈log₂(n+1)⌉, tức bằng cận dưới của mọi cây nhị phân. Chèn dãy tăng dần vào AVL cho cây gần như đầy đủ.
- **AVL ngẫu nhiên** cao 12, 16, 20 và nằm dưới cận lý thuyết 1,4405·log₂(n+2) − 0,3277 (khoảng 14,0; 18,8; 23,6). Độ lệch chuẩn của chiều cao bằng 0 nghĩa là cả 10 seed cho cùng chiều cao ở mỗi n; điều này hợp lý vì chiều cao AVL bị chặn rất sát.
- **BST ngẫu nhiên**: độ sâu TB (11,74; 16,53; 21,07) sát công thức 2(1+1/n)Hₙ − 3 (khoảng 11,99; 16,58; 21,18). Ở n = 1.000 số đo thấp hơn lý thuyết khoảng 0,25, nhỏ hơn hai lần sai số chuẩn (0,47/√10 ≈ 0,15 mỗi bên), nên chấp nhận được với 10 seed. Chiều cao (21,4; 31,4; 40,4) nằm trong khoảng kỳ vọng và lớn hơn độ sâu TB gần gấp đôi, đúng như lưu ý ở trên: không so chiều cao với 2 ln n.
- **Số lần xoay của AVL**: với dữ liệu sắp xếp là 990, 9.986, 99.983 lần, đúng bằng n − chiều cao (khớp giá trị tham chiếu); với dữ liệu ngẫu nhiên khoảng 0,46·n lần (trung bình 457,8; 4.669; 46.563). Cây ngẫu nhiên cần ít xoay hơn nhiều vì nó vốn đã khá cân bằng.
- **Tác dụng của cân bằng**: ở n = 100.000, dữ liệu sắp xếp làm BST cao 100.000 còn AVL chỉ cao 17; với dữ liệu ngẫu nhiên, AVL (20) cao khoảng một nửa BST (40,4) và độ sâu TB giảm từ 21,07 xuống 15,93.
- Cân bằng giúp tránh suy biến hoàn toàn trên dữ liệu sắp xếp, nhưng với dữ liệu ngẫu nhiên thì phần tìm kiếm của AVL vẫn chậm hơn BST (12,7 ms vs 7,6 ms ở n = 100.000)—mình đã đối chiếu lại với CSV và ghi chú là giả thuyết cache/bộ nhớ vì chưa có thí nghiệm kiểm chứng riêng.

### Về thời gian (ngoài yêu cầu 4, để đối chiếu)
- BST sắp xếp ở n = 100.000 mất khoảng 12,8 giây để dựng và 15,0 giây để tìm, trong khi AVL chỉ mất 11,3 ms và 4,1 ms. Thời gian BST tăng gần 113 lần khi n tăng 10 lần (10.000 → 100.000), phù hợp với O(n²).
- Với dữ liệu ngẫu nhiên, AVL dựng và tìm chậm hơn BST (n = 100.000: dựng 25,9 ms so với 16,9 ms; tìm 12,7 ms so với 7,6 ms) dù có độ sâu TB nhỏ hơn. Chi phí cân bằng và cập nhật `height` giải thích phần dựng. Phần tìm thì ít phép so sánh hơn mà vẫn chậm hơn, nên chi phí nhiều khả năng nằm ở truy cập bộ nhớ chứ không ở số phép so sánh. Dấu hiệu: với dữ liệu sắp xếp (tìm theo thứ tự tăng dần) AVL chỉ mất 4,1 ms, còn dữ liệu ngẫu nhiên (tìm theo thứ tự đã chèn, đã xáo trộn) mất 12,7 ms trên cây cùng cỡ. Đây mới là giả thuyết, chưa được kiểm chứng bằng thí nghiệm: có thể do node AVL lớn hơn (có thêm trường `height`) hoặc do vị trí các node trong bộ nhớ.
- Ở n = 1.000 thời gian chỉ cỡ chục micro-giây, nhiễu lớn, nên không dùng để kết luận. Mỗi ô thời gian trong CSV chỉ đo một lần (không lặp lại), đây là một hạn chế.

### Bằng chứng
- `src/utils.h` (`treeStats`) và `tests/test_utils.cpp`: kiểm trên cây dựng tay (chuỗi, cây đầy đủ).
- CSV thô `results.csv` (commit chạy `aac9bf2`), bảng tổng hợp `report/figures/table.md` (commit [`345956a`](https://github.com/NinoEren/DSA-finalproject-BST-AVL/commit/345956a01700422d7981a4010a4fc0d27e56537b)); độ lệch chuẩn trong bảng là độ lệch chuẩn mẫu (chia n − 1) trên 10 seed.
- Số liệu truy được về dòng CSV: ví dụ BST ngẫu nhiên n = 100.000, 10 dòng seed 0–9 có chiều cao 39, 40, 44, 39, 44, 38, 41, 37, 42, 40, trung bình 40,4.
- Kiểm thử quy mô lớn n = 100.000 và kiểm tra stack chạy trên GitHub Codespaces (Linux), vì Windows CMD/PowerShell không có `ulimit -s`. Build bằng `g++ -std=c++17 -O2 -g -Isrc` (giữ `assert`, không dùng `-DNDEBUG`), chạy bộ test invariant, BST, edge; riêng BST chạy trong subshell `( ulimit -s 512; ./build/test_bst )` để kiểm tra không tràn stack. Log và exit code lưu trong `tests/output/` (ví dụ `bst_stack_512kb.txt`).
- Máy: Lenovo LOQ 15ARP9. Biểu đồ: [chiều cao](figures/height.png), [độ sâu tìm kiếm TB](figures/avg_depth.png).

### Tự làm / có hỗ trợ AI
- Có hỗ trợ AI (Claude): tổng hợp bảng trong `report/figures/table.md`. Mình đã tự kiểm tra lại các số trong bảng với CSV thô và không thấy vấn đề.
- treeStats: Claude đưa sơ đồ code, Lộc bổ sung bản lặp, kiểm tra và ghi chú. bench.cpp: Claude tạo khung và viết phần mở rộng (n, seed, cột commit/flags); Lộc sửa, build, chạy.
- Claude cũng tính lại độc lập trung bình và độ lệch chuẩn từ CSV thô, kết quả khớp với `report/figures/table.md`.
- Mình tự: đối chiếu số liệu với kỳ vọng ở Mục 12 và viết phần nhận xét.

# Self-Explanation: Yêu cầu 5 (4 ca xoay)

bf = h(trái) − h(phải). Nút mất cân bằng khi |bf| > 1.

## LL: bf(y) > 1, bf(con trái) >= 0, xoay phải quanh y
- Con trỏ đổi: x->right từ T2 sang y; y->left từ x sang T2;
  cha trỏ vào x thay vì y (nhờ giá trị trả về).
- Inorder trước và sau đều là T1, x, T2, y, T3 nên vẫn đúng thứ tự BST.
- Chiều cao (khi insert): T1 = h+1, T2 = T3 = h. Trước khi xoay cây cao h+3,
  sau khi xoay cao h+2, bằng trước khi chèn, nên tổ tiên không bị ảnh hưởng.
- Cập nhật height: y trước, x sau.
![LL](figures/rotations/ll.png)

## RR: bf(x) < −1, bf(con phải) <= 0, xoay trái quanh x
Đối xứng gương của LL.
![RR](figures/rotations/rr.png)

## LR: bf > 1, bf(con trái) < 0
Xoay trái con trái (đưa về dạng LL), rồi xoay phải nút mất cân bằng.
Nút cháu lên làm gốc; hai phép xoay đều giữ nguyên inorder.
![LR](figures/rotations/lr.png)

## RL: bf < −1, bf(con phải) > 0
Xoay phải con phải (đưa về dạng RR), rồi xoay trái nút mất cân bằng.
![RL](figures/rotations/rl.png)

## Erase, con có bf = 0
Dùng xoay đơn. Chiều cao cây con không đổi sau khi xoay.
![erase](figures/rotations/erase_bf0.png)

## Tự làm vs. AI
- AI đưa bản đối chiếu và viết script vẽ hình; Lộc điều chỉnh và kiểm tra.

## Bằng chứng
- test_handtrace: A1 (RR), A3 (LR). test_avl_invariant: 420.000 thao tác.

# Phân tích độ phức tạp

Quy ước: chiều cao h là số nút trên đường dài nhất (cây rỗng = 0, một nút = 1).

## 1. Số nút ít nhất của cây AVL cao h
Gọi N(h) là số nút ít nhất của cây AVL cao h. Cây cao h phải có một cây con cao h−1.
Do |h(trái) − h(phải)| ≤ 1 và ta muốn ít nút nhất, cây con còn lại cao h−2. Cộng thêm gốc:

N(0) = 0, N(1) = 1, N(h) = N(h−1) + N(h−2) + 1 (h ≥ 2)

## 2. Chứng minh N(h) = F(h+2) − 1
F là dãy Fibonacci, F(1) = F(2) = 1.

- Cơ sở: N(0) = 0 = F(2) − 1; N(1) = 1 = F(3) − 1.
- Quy nạp: giả sử công thức đúng với h−1 và h−2 (h ≥ 2). Khi đó
  N(h) = (F(h+1) − 1) + (F(h) − 1) + 1 = F(h+2) − 1.

## 3. Cận chiều cao
Cây AVL có n nút, cao h thì n ≥ N(h) = F(h+2) − 1.
Theo công thức Binet, F(k) = (φ^k − ψ^k)/√5 với φ = (1+√5)/2, ψ = (1−√5)/2.
Vì |ψ^k|/√5 < 1 nên F(h+2) > φ^(h+2)/√5 − 1. Do đó n > φ^(h+2)/√5 − 2, tức là

h < log_φ(n+2) + log_φ(√5) − 2 ≈ 1,4405·log₂(n+2) − 0,3277

Vậy h = O(log n).

## 4. Chi phí thao tác AVL
Mỗi phép xoay chỉ đổi một số con trỏ và height cố định nên tốn O(1).

- **search:** đi một đường từ gốc xuống: O(log n).
- **insert:** đi xuống O(log n), quay lui cập nhật height O(log n). Cần nhiều nhất 1 ca cân bằng
  (đơn hoặc kép): sau khi xoay, cây con trở về đúng chiều cao trước khi chèn, nên các tổ tiên
  không bị mất cân bằng.
- **erase:** đi xuống và quay lui O(log n). Sau khi xoay, cây con có thể thấp đi 1, làm tổ tiên
  mất cân bằng tiếp, nên có thể cần O(log n) ca xoay. Tổng vẫn là O(log n).
- **Bộ nhớ:** O(n) cho các nút; đệ quy dùng thêm O(log n) stack.

## 5. BST thường
**Xấu nhất:** khi khoá được chèn theo thứ tự tăng (hoặc giảm), cây thành một chuỗi cao n.
search, insert, erase tốn O(n). Dựng cây cần n(n−1)/2 lượt đi qua nút, tức O(n²).
Độ sâu trung bình là (n+1)/2.

**Trung bình (n khoá chèn theo hoán vị ngẫu nhiên đều):** gọi C(n) là kỳ vọng tổng độ sâu
mọi nút. Gốc là khoá thứ k với xác suất 1/n, và mỗi nút được cộng 1 tầng tại gốc:

C(n) = n + (1/n)·Σₖ [C(k−1) + C(n−k)] = n + (2/n)·Σᵢ₌₀ⁿ⁻¹ C(i), C(0) = 0

Lấy n·C(n) − (n−1)·C(n−1) được n·C(n) = (n+1)·C(n−1) + 2n − 1.
Giải ra C(n) = 2(n+1)·Hₙ − 3n, với Hₙ = 1 + 1/2 + ... + 1/n.

Độ sâu trung bình: C(n)/n = 2(1 + 1/n)·Hₙ − 3 ≈ 2 ln n − 1,85 = O(log n).

Đây là độ sâu **trung bình**, không phải chiều cao. Chiều cao kỳ vọng của BST ngẫu nhiên
tiệm cận 4,311·ln n. BST không có gì bảo đảm O(log n) với mọi thứ tự chèn.

## 6. Tóm tắt

| Thao tác | BST trung bình | BST xấu nhất | AVL xấu nhất |
|---|---|---|---|
| search / insert / erase | O(log n) | O(n) | O(log n) |
| Số ca xoay khi insert | — | — | ≤ 1 |
| Số ca xoay khi erase | — | — | O(log n) |

## 7. Đối chiếu lý thuyết và thực nghiệm

Nguồn: results.csv (random: trung bình 10 seed 0–9; sorted: 1 lần chạy).

| n | BST random, độ sâu TB (đo / lý thuyết) | BST random, chiều cao | AVL random, chiều cao | AVL sorted, chiều cao | Cận trên AVL | Cận dưới |
|---:|---:|---:|---:|---:|---:|---:|
| 1.000 | 11,741 / 11,986 | 21,4 | 12 | 10 | 14,0 | 10 |
| 10.000 | 16,531 / 16,577 | 31,4 | 16 | 14 | 18,8 | 14 |
| 100.000 | 21,069 / 21,181 | 40,4 | 20 | 17 | 23,6 | 17 |

BST sorted: chiều cao đúng bằng n, độ sâu TB đúng bằng (n+1)/2
(500,5; 5.000,5; 50.000,5).

### Nhận xét
1. **BST random:** độ sâu trung bình đo được thấp hơn lý thuyết khoảng 2,0% (n = 1.000),
0,3% (n = 10.000) và 0,5% (n = 100.000). Công thức cho giá trị kỳ vọng trên mọi hoán vị,
còn thí nghiệm chỉ lấy 10 seed. Cả ba độ lệch đều nhỏ hơn độ lệch chuẩn giữa các seed
(0,47; 0,82; 0,32).

2. **AVL:** chiều cao đo được (12, 16, 20 với dữ liệu random) thấp hơn cận trên
(14,0; 18,8; 23,6). Cận trên ứng với cây AVL ít nút nhất cho mỗi chiều cao (cây Fibonacci).
Cây sinh từ dữ liệu trong thí nghiệm không lệch đến mức đó.

3. **Dữ liệu sorted:** khi n tăng 10 lần, chiều cao BST cũng tăng 10 lần (h = n, tức O(n)).
Chiều cao AVL chỉ tăng 3–4 tầng (10, 14, 17), gần với log₂10 ≈ 3,3, đúng với O(log n).

# Biểu đồ so sánh

![Chiều cao](figures/height.png)

![Độ sâu tìm kiếm trung bình](figures/avg_depth.png)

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

# Đánh giá trung thực và hạn chế

## 1. Kết quả khớp lý thuyết đến đâu

| Nội dung | Lý thuyết | Đo được | Nhận xét |
|---|---|---|---|
| BST sắp xếp: chiều cao | n | 1.000 / 10.000 / 100.000 | Khớp chính xác (cây suy biến thành chuỗi) |
| BST sắp xếp: độ sâu TB | (n+1)/2 | 500,5 / 5.000,5 / 50.000,5 | Khớp chính xác |
| AVL sắp xếp: chiều cao | ⌈log₂(n+1)⌉ | 10 / 14 / 17 | Khớp chính xác, bằng cận dưới của mọi cây nhị phân |
| AVL sắp xếp: số xoay khi chèn | n − chiều cao | 990 / 9.986 / 99.983 | Khớp chính xác |
| AVL ngẫu nhiên: chiều cao | ≤ 1,4405·log₂(n+2) − 0,3277 (14,0 / 18,8 / 23,6) | 12 / 16 / 20 | Nằm dưới cận |
| BST ngẫu nhiên: độ sâu TB | 2(1+1/n)Hₙ − 3 (≈ 11,99 / 16,58 / 21,18) | 11,74 / 16,53 / 21,07 | Sát lý thuyết |
| BST ngẫu nhiên: chiều cao | khoảng 4,311·ln n − 1,953·ln ln n + O(1) | 21,4 / 31,4 / 40,4 | Nằm trong khoảng kỳ vọng của đề |

Ở n = 1.000, độ sâu TB của BST ngẫu nhiên thấp hơn lý thuyết khoảng 0,25. Mức lệch này nhỏ hơn hai lần sai số chuẩn của 10 seed (khoảng 0,15), nên chấp nhận được.
Nhóm không chỉnh số liệu cho khớp lý thuyết.

## 2. Hạn chế

- **Một máy, một lần đo.** Mọi số liệu thời gian đo trên một máy (Lenovo LOQ 15ARP9), mỗi ô trong CSV chỉ đo **một lần**, không lặp lại. Ở n = 1.000 thời gian chỉ cỡ chục micro-giây, nhiễu lớn, nên không dùng để kết luận. Kết quả thời gian chỉ nên đọc theo bậc độ lớn (ví dụ BST sắp xếp n = 100.000 chậm hơn AVL hàng nghìn lần).
- **Khoá kiểu `int`.** Kết quả không nói gì về khoá dạng khác (chuỗi, đối tượng) nơi chi phí so sánh khác.
- **Kiểm bất biến.** Sau mỗi thao tác chỉ làm trên cây nhỏ (khoảng khoá 64–1.000). Ở n = 100.000 chỉ kiểm định kỳ mỗi 1.000 thao tác (`test_avl_large`).
- **Sanitizer.** 8 test pass với ASan và UBSan trên Linux (g++ 13.3.0); chưa chạy sanitizer cho `bench`.
- **Kiểm tra chéo bằng tay.** Chương trình in từng bước cho A1, A3, A5, A8; báo cáo chưa kèm bản tính tay để đối chiếu.
- **Nguyên nhân AVL tìm chậm hơn BST là giả thuyết.** Với dữ liệu ngẫu nhiên AVL tìm chậm hơn BST (n = 100.000: 12,7 ms so với 7,6 ms) dù độ sâu TB nhỏ hơn. Nhóm chưa làm thí nghiệm để xác nhận nguyên nhân. Giả thuyết là node AVL lớn hơn (thêm trường `height`) và cách các node nằm trong bộ nhớ (cache).
- **Cột `flags` trong CSV do chương trình gán cứng** là `-O2 -DNDEBUG` khi có `NDEBUG`, không đọc cờ thật của trình biên dịch. CMake đặt `-O2 -DNDEBUG` cho target `bench`.
- **Biểu đồ** (`report/figures/height.png`, `avg_depth.png`) chỉ biểu diễn chiều cao và độ sâu TB; thời gian build/search chỉ có trong bảng. 
- **Chưa có test riêng cho bộ sinh dữ liệu** (`gen.h`). Tính đúng được kiểm gián tiếp (benchmark kiểm mọi khoá chèn đều tìm thấy, dữ liệu sắp xếp trùng công thức).

## 3. Điều chưa đo

- Tìm kiếm **thất bại** (chỉ đo tìm thành công, mỗi khoá một lần).
- Workload **xoá nhiều** (chỉ đo chèn rồi tìm; erase được kiểm đúng sai nhưng không đo thời gian).
- n lớn hơn 100.000, nhiều máy hoặc nhiều trình biên dịch khác nhau.
- Ảnh hưởng của cấu hình cache lên thời gian tìm kiếm (mới nêu giả thuyết).

## 4. Kết luận

Trong phạm vi đã đo, số liệu khớp lý thuyết: AVL giữ chiều cao cỡ log n ở cả hai loại dữ liệu, còn BST không cân bằng suy biến thành O(n) khi dữ liệu đã sắp xếp. Chi phí đổi lại là AVL dựng cây và (ở dữ liệu ngẫu nhiên) tìm kiếm chậm hơn BST, và nhóm chưa xác nhận được nguyên nhân của phần tìm kiếm.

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
