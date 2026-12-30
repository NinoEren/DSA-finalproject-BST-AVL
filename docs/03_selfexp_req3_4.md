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
- Máy: Lenovo LOQ 15ARP9. Biểu đồ: [chiều cao](../report/figures/height.png), [độ sâu tìm kiếm TB](../report/figures/avg_depth.png).

### Tự làm / có hỗ trợ AI
- Có hỗ trợ AI (Claude): tổng hợp bảng trong `report/figures/table.md`. Mình đã tự kiểm tra lại các số trong bảng với CSV thô và không thấy vấn đề.
- `treeStats` và `bench.cpp` do Lộc viết.
- Claude cũng tính lại độc lập trung bình và độ lệch chuẩn từ CSV thô, kết quả khớp với `report/figures/table.md`.
- Mình tự: đối chiếu số liệu với kỳ vọng ở Mục 12 và viết phần nhận xét.