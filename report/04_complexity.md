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