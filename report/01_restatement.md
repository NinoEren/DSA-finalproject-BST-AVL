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