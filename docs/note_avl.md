# Ghi chú AVL (TAOCP Vol. 3, 6.2.3)

> BẢN NHÁP do AI soạn. Lộc đọc và kiểm tra.

Quy ước (docs/design.md): chiều cao = số nút trên đường dài nhất, cây rỗng = 0, một nút = 1.
Hệ số cân bằng của nút: **bf = h(trái) − h(phải)**.

## 1. Bất biến AVL

Tại **mọi** nút: |h(trái) − h(phải)| ≤ 1, tức bf ∈ {−1, 0, +1}.

Cây BST thường không có ràng buộc này nên chèn dữ liệu đã sắp xếp sẽ thành một chuỗi (chiều cao n).
AVL giữ ràng buộc bằng cách "xoay" sau mỗi lần chèn hoặc xoá làm bf thành ±2.

## 2. Vì sao chiều cao AVL cỡ log n

Gọi N(h) là số nút ÍT NHẤT của một cây AVL có chiều cao h. Cây ít nút nhất có gốc, một cây con cao h−1
và một cây con cao h−2 (cũng ít nút nhất, vì chênh lệch tối đa là 1):

- N(0) = 0, N(1) = 1
- N(h) = N(h−1) + N(h−2) + 1

Tính vài giá trị: N(2) = 2, N(3) = 4, N(4) = 7, N(5) = 12, N(6) = 20.
Công thức đóng: N(h) = F(h+2) − 1 (F là dãy Fibonacci: F(1) = F(2) = 1).
Kiểm tra: N(4) = F(6) − 1 = 8 − 1 = 7 ✓.

Fibonacci tăng theo cấp số nhân (cỡ φ^h, φ ≈ 1,618), nên n ≥ N(h) suy ra:

h ≤ 1,4405 · log₂(n + 2) − 0,3277 = O(log n)

Hệ quả: search, insert, erase đều đi theo một đường từ gốc xuống nên tốn O(log n).

## 3. Bốn ca xoay

Khi một nút (gọi là T) có bf = ±2, xét bf của con nằm phía nặng hơn:

| Ca | bf(T) | bf(con nặng) | Cách sửa |
|----|-------|--------------|----------|
| LL | +2 | +1 (hoặc 0 khi erase) | xoay phải tại T |
| RR | −2 | −1 (hoặc 0 khi erase) | xoay trái tại T |
| LR | +2 | −1 | xoay trái tại con trái, rồi xoay phải tại T |
| RL | −2 | +1 | xoay phải tại con phải, rồi xoay trái tại T |

Ví dụ nhỏ:
- LL: chèn 8, 4, 2 → nút 8 có bf = +2, con trái 4 có bf = +1 → xoay phải → gốc 4, con trái 2, con phải 8.
- LR: chèn 8, 2, 4 → nút 8 có bf = +2, con trái 2 có bf = −1 → xoay trái tại 2 (thành 8–4–2 lệch trái, dạng LL), rồi xoay phải tại 8 → gốc 4, con trái 2, con phải 8.

Ý nghĩa: sau khi xoay, thứ tự BST (trái < gốc < phải) vẫn đúng và chiều cao hai cây con chênh nhau tối đa 1.

Khi **insert**: sau tối đa 1 lần xoay (đơn hoặc kép) toàn cây đã cân bằng.
Khi **erase**: có thể phải xoay ở nhiều tổ tiên (tối đa O(log n) lần), và con nặng có thể có bf = 0.
Trường hợp bf(con) = 0 chỉ xảy ra khi erase: dùng xoay đơn (LL hoặc RR), và chiều cao cây con sau xoay KHÔNG giảm.

## 4. Tự kiểm tra (Lộc trả lời bằng lời, không nhìn ghi chú)

1. Vì sao cây ít nút nhất cho chiều cao h lại có cây con cao h−1 và h−2 mà không phải hai cây cùng cao h−1?
2. Chèn 3, 2, 1 rồi 3, 1, 2: mỗi dãy rơi vào ca nào? Vẽ cây trước và sau xoay.
3. Vì sao insert chỉ cần tối đa một lần xoay, còn erase thì có thể nhiều lần?
4. Nếu bf(con nặng) = 0 mà dùng xoay kép thay vì xoay đơn thì chuyện gì xảy ra?

1.Có hai ràng buộc:
Để cây cao đúng h, ít nhất một cây con phải cao h−1.
Cây con còn lại nên nhỏ nhất có thể để tổng số nút ít nhất. Bất biến AVL cho phép chênh lệch tối đa 1, nên cây con đó thấp nhất là h−2.
Nếu cả hai cây con đều cao h−1 thì ta dùng nhiều nút hơn mà không có lợi gì. Cây càng thấp thì càng ít nút, nên chọn h−2. Vì vậy N(h) = 1 + N(h−1) + N(h−2).

2.
Dãy 3, 2, 1 là ca LL (nút 3 có bf = +2, con trái 2 có bf = +1). Xoay phải tại 3:

Trước:   3          Sau:    2
        /                  / \
       2                  1   3
      /
     1

Dãy 3, 1, 2 là ca LR (nút 3 có bf = +2, con trái 1 có bf = −1). Xoay trái tại 1, rồi xoay phải tại 3:

Trước:   3     Giữa:   3      Sau:    2
        /             /              / \
       1             2              1   3
        \           /
         2         1

3.
Insert: chỗ mất cân bằng đầu tiên (từ dưới lên) là nơi cây con vừa cao thêm 1. Sau khi xoay, chiều cao cây con đó trở về đúng bằng lúc trước khi chèn. Các tổ tiên phía trên không thấy chiều cao đổi nên không mất cân bằng. Chỉ cần một lần xoay (đơn hoặc kép).
Erase: xoá làm một cây con thấp đi 1. Sau khi xoay (khi con nặng có bf = ±1), cây con đó vẫn có thể thấp hơn lúc đầu 1 tầng. Tổ tiên phía trên lại có thể mất cân bằng, nên phải xoay tiếp, cứ thế lên tới gốc. Tối đa O(log n) lần.

4.
Xoay kép có thể để lại một nút có bf = 2, tức là chưa sửa được. Ví dụ:
Cây 10 với con phải 11 (cao 1), con trái 5 (cao 3). Nút 5 có con trái 3 (con 2, cao 2) và con phải 7 (con 8, cao 2). Nút 5 có bf = 0.
Xoay trái tại 5: 7 lên làm gốc cây con và 5 xuống làm con trái của 7. Nút 5 lúc này có con trái cao 2, con phải rỗng, nên bf = 2. Vẫn mất cân bằng.
