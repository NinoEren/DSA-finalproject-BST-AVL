# Self-Explanation: Cây AVL (bản nháp)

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