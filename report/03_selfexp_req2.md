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