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

[CHỜ PHƯỚC: Design]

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
Nguồn: `report/table.md` (tổng hợp từ CSV thô). Dữ liệu ngẫu nhiên là trung bình ± độ lệch chuẩn của 10 seed; dữ liệu sắp xếp chỉ chạy một lượt nên không có độ lệch chuẩn. Cột kỳ vọng lấy từ giá trị tham chiếu của đề (Mục 12 của kế hoạch).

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
- CSV thô `results.csv` (commit chạy `aac9bf2`), bảng tổng hợp `report/table.md` (commit [`345956a`](https://github.com/NinoEren/DSA-finalproject-BST-AVL/commit/345956a01700422d7981a4010a4fc0d27e56537b)); độ lệch chuẩn trong bảng là độ lệch chuẩn mẫu (chia n − 1) trên 10 seed.
- Số liệu truy được về dòng CSV: ví dụ BST ngẫu nhiên n = 100.000, 10 dòng seed 0–9 có chiều cao 39, 40, 44, 39, 44, 38, 41, 37, 42, 40, trung bình 40,4.
- Kiểm thử quy mô lớn n = 100.000 và kiểm tra stack chạy trên GitHub Codespaces (Linux), vì Windows CMD/PowerShell không có `ulimit -s`. Build bằng `g++ -std=c++17 -O2 -g -Isrc` (giữ `assert`, không dùng `-DNDEBUG`), chạy bộ test invariant, BST, edge; riêng BST chạy trong subshell `( ulimit -s 512; ./build/test_bst )` để kiểm tra không tràn stack. Log và exit code lưu trong `tests/output/` (ví dụ `bst_stack_512kb.txt`).
- Máy: Lenovo LOQ 15ARP9. Do không có biểu đồ, kết quả được trình bày bằng bảng ở trên.

### Tự làm / có hỗ trợ AI
- Có hỗ trợ AI (Claude): tổng hợp bảng trong `report/table.md`. Mình đã tự kiểm tra lại các số trong bảng với CSV thô và không thấy vấn đề.
- `treeStats` và `bench.cpp` do Lộc viết.
- Claude cũng tính lại độc lập trung bình và độ lệch chuẩn từ CSV thô, kết quả khớp với `report/table.md`.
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

## Biểu đồ so sánh
![Chiều cao](figures/height.png)
![Độ sâu TB](figures/avg_depth.png)

[CHỜ PHƯỚC: Test evidence]

[CHỜ PHƯỚC: Đánh giá trung thực, ảnh tính tay]