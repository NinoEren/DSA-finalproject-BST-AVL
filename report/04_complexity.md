# Phân tích độ phức tạp

## 1. Số nút ít nhất của cây AVL cao h
(Vì sao N(h) = N(h−1) + N(h−2) + 1? Ghi N(0), N(1).)

## 2. Chứng minh N(h) = F(h+2) − 1
(Quy nạp: kiểm h = 0, 1; giả sử đúng tới h−1; suy ra h.)

## 3. Cận chiều cao
(Từ n ≥ F(h+2) − 1 suy ra h ≤ 1,4405·log₂(n+2) − 0,3277.)

## 4. Chi phí thao tác AVL
(search, insert, erase; insert cần mấy lần xoay, erase mấy lần, vì sao?)

## 5. BST thường
(Xấu nhất khi nào? Trung bình với khoá ngẫu nhiên là bao nhiêu?)