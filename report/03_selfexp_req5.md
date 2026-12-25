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