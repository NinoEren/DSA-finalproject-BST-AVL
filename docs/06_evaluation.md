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
- **Kiểm bất biến đầy đủ chỉ ở n nhỏ.** Gọi `checkInvariant` sau mỗi thao tác tốn O(n) mỗi lần nên chỉ làm được trên cây nhỏ (khoảng khoá 64–1.000 trong `test_avl_invariant`). Với n = 100.000, bất biến được kiểm `[theo chu kỳ, ví dụ mỗi 1.000 thao tác, và ở cuối: xác nhận lại theo test thật]`, không phải sau mỗi thao tác.
- **Sanitizer.** `[Đã / chưa chạy ASan/UBSan. Nếu chưa: ghi rõ test chỉ chạy với assert bật, chưa có kiểm tra bộ nhớ bằng sanitizer.]`
- **Phạm vi kiểm tra chéo bằng tay.** Có bản vẽ tay cho cả 8 ví dụ A1–A8, nhưng `test_handtrace.cpp` hiện chỉ in từng bước cho `[A1, A3, A5, A8; cập nhật theo file thật]`. Các ví dụ còn lại chỉ đối chiếu ở cây cuối hoặc bằng bản vẽ.
- **Nguyên nhân AVL tìm chậm hơn BST là giả thuyết.** Với dữ liệu ngẫu nhiên AVL tìm chậm hơn BST (n = 100.000: 12,7 ms so với 7,6 ms) dù độ sâu TB nhỏ hơn. Nhóm chưa làm thí nghiệm để xác nhận nguyên nhân. Giả thuyết là node AVL lớn hơn (thêm trường `height`) và cách các node nằm trong bộ nhớ (cache).
- **Cột `flags` trong CSV do chương trình gán cứng** là `-O2 -DNDEBUG` khi có `NDEBUG`, không đọc cờ thật của trình biên dịch. `[Xác nhận lần chạy thật dùng -O2.]`
- **Biểu đồ** (`report/figures/height.png`, `avg_depth.png`) chỉ biểu diễn chiều cao và độ sâu TB; thời gian build/search chỉ có trong bảng. 
- **Chưa có test riêng cho bộ sinh dữ liệu** (`gen.h`). Tính đúng được kiểm gián tiếp (benchmark kiểm mọi khoá chèn đều tìm thấy, dữ liệu sắp xếp trùng công thức).

## 3. Điều chưa đo

- Tìm kiếm **thất bại** (chỉ đo tìm thành công, mỗi khoá một lần).
- Workload **xoá nhiều** (chỉ đo chèn rồi tìm; erase được kiểm đúng sai nhưng không đo thời gian).
- n lớn hơn 100.000, nhiều máy hoặc nhiều trình biên dịch khác nhau.
- Ảnh hưởng của cấu hình cache lên thời gian tìm kiếm (mới nêu giả thuyết).

## 4. Kết luận

Trong phạm vi đã đo, số liệu khớp lý thuyết: AVL giữ chiều cao cỡ log n ở cả hai loại dữ liệu, còn BST không cân bằng suy biến thành O(n) khi dữ liệu đã sắp xếp. Chi phí đổi lại là AVL dựng cây và (ở dữ liệu ngẫu nhiên) tìm kiếm chậm hơn BST, và nhóm chưa xác nhận được nguyên nhân của phần tìm kiếm.
