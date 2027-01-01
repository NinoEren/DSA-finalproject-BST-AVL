# Ví dụ tính tay A1–A8 (Phụ lục A)

Quy ước: chiều cao cây rỗng = 0, một nút = 1; `bf = hL − hR`; `.` là con rỗng.
Cây viết dạng ngoặc lồng, ví dụ `30(20(10,25),40(.,50))`.
Ở mỗi bước chỉ ghi nút mất cân bằng **thấp nhất** (nơi xoay).

## A1 — Chèn 10, 20, 30

| Bước | Cây sau bước | Nút mất cân bằng | Ca / cách sửa |
|---|---|---|---|
| chèn 10 | `10` | — | — |
| chèn 20 | `10(.,20)` | — | — |
| chèn 30 | `20(10,30)` | 10 (bf = −2, con phải 20 có bf = −1) | RR: xoay trái tại 10 |

Cây cuối: `20(10,30)`, chiều cao 2. Sơ đồ từng bước: `![Sơ đồ A1](evidence/A1.png)`

## A2 — Chèn 30, 20, 10

| Bước | Cây sau bước | Nút mất cân bằng | Ca / cách sửa |
|---|---|---|---|
| chèn 30 | `30` | — | — |
| chèn 20 | `30(20,.)` | — | — |
| chèn 10 | `20(10,30)` | 30 (bf = +2, con trái 20 có bf = +1) | LL: xoay phải tại 30 |

Cây cuối: `20(10,30)`, chiều cao 2.

## A3 — Chèn 30, 10, 20

| Bước | Cây sau bước | Nút mất cân bằng | Ca / cách sửa |
|---|---|---|---|
| chèn 30 | `30` | — | — |
| chèn 10 | `30(10,.)` | — | — |
| chèn 20 | `20(10,30)` | 30 (bf = +2, con trái 10 có bf = −1) | LR: xoay trái tại 10, rồi xoay phải tại 30 |

Cây cuối: `20(10,30)`, chiều cao 2. Sơ đồ từng bước: `![Sơ đồ A3](evidence/A3.png)`

## A4 — Chèn 10, 30, 20

| Bước | Cây sau bước | Nút mất cân bằng | Ca / cách sửa |
|---|---|---|---|
| chèn 10 | `10` | — | — |
| chèn 30 | `10(.,30)` | — | — |
| chèn 20 | `20(10,30)` | 10 (bf = −2, con phải 30 có bf = +1) | RL: xoay phải tại 30, rồi xoay trái tại 10 |

Cây cuối: `20(10,30)`, chiều cao 2.

## A5 — Chèn 10, 20, 30, 40, 50, 25

| Bước | Cây sau bước | Nút mất cân bằng | Ca / cách sửa |
|---|---|---|---|
| chèn 10 | `10` | — | — |
| chèn 20 | `10(.,20)` | — | — |
| chèn 30 | `20(10,30)` | 10 (bf = −2, con phải 20 có bf = −1) | RR: xoay trái tại 10 |
| chèn 40 | `20(10,30(.,40))` | — | — |
| chèn 50 | `20(10,40(30,50))` | 30 (bf = −2, con phải 40 có bf = −1) | RR: xoay trái tại 30 |
| chèn 25 | `30(20(10,25),40(.,50))` | 20 (bf = −2, con phải 40 có bf = +1) | RL: xoay phải tại 40, rồi xoay trái tại 20 |

Cây cuối: `30(20(10,25),40(.,50))`, chiều cao 3. Sơ đồ từng bước: `![Sơ đồ A5](evidence/A5.png)`

## A6 — Chèn 50, 40, 30, 20, 10, 35

| Bước | Cây sau bước | Nút mất cân bằng | Ca / cách sửa |
|---|---|---|---|
| chèn 50 | `50` | — | — |
| chèn 40 | `50(40,.)` | — | — |
| chèn 30 | `40(30,50)` | 50 (bf = +2, con trái 40 có bf = +1) | LL: xoay phải tại 50 |
| chèn 20 | `40(30(20,.),50)` | — | — |
| chèn 10 | `40(20(10,30),50)` | 30 (bf = +2, con trái 20 có bf = +1) | LL: xoay phải tại 30 |
| chèn 35 | `30(20(10,.),40(35,50))` | 40 (bf = +2, con trái 20 có bf = −1) | LR: xoay trái tại 20, rồi xoay phải tại 40 |

Cây cuối: `30(20(10,.),40(35,50))`, chiều cao 3.

Đối xứng với A5: ánh xạ k → 60 − k rồi đổi trái/phải thì cây cuối của A5 thành cây cuối của A6; mỗi ca xoay cũng đối xứng (RR ↔ LL, RL ↔ LR).

## A7 — Chèn 7, 15, 6, 4, 11, 10, 1, 2 rồi xoá 6

| Bước | Cây sau bước | Nút mất cân bằng | Ca / cách sửa |
|---|---|---|---|
| chèn 7 | `7` | — | — |
| chèn 15 | `7(.,15)` | — | — |
| chèn 6 | `7(6,15)` | — | — |
| chèn 4 | `7(6(4,.),15)` | — | — |
| chèn 11 | `7(6(4,.),15(11,.))` | — | — |
| chèn 10 | `7(6(4,.),11(10,15))` | 15 (bf = +2, con trái 11 có bf = +1) | LL: xoay phải tại 15 |
| chèn 1 | `7(4(1,6),11(10,15))` | 6 (bf = +2, con trái 4 có bf = +1) | LL: xoay phải tại 6 |
| chèn 2 | `7(4(1(.,2),6),11(10,15))` | — | — |
| xoá 6 | `7(2(1,4),11(10,15))` | 4 (bf = +2, con trái 1 có bf = −1) | LR: xoay trái tại 1, rồi xoay phải tại 4 |

Cây cuối: `7(2(1,4),11(10,15))`, chiều cao 3.

## A8 — Chèn 20, 10, 30, 5, 15 rồi xoá 30

| Bước | Cây sau bước | Nút mất cân bằng | Ca / cách sửa |
|---|---|---|---|
| chèn 20 | `20` | — | — |
| chèn 10 | `20(10,.)` | — | — |
| chèn 30 | `20(10,30)` | — | — |
| chèn 5 | `20(10(5,.),30)` | — | — |
| chèn 15 | `20(10(5,15),30)` | — | — |
| xoá 30 | `10(5,20(15,.))` | 20 (bf = +2, con trái 10 có bf = **0**) | LL: xoay đơn phải tại 20 (không dùng xoay kép) |

Cây cuối: `10(5,20(15,.))`, chiều cao 3. Chiều cao cây con sau khi xoay **không giảm** (bf con = 0 chỉ xảy ra khi xoá). Sơ đồ từng bước: `![Sơ đồ A8](evidence/A8.png)`

## Đối chiếu với output chương trình

Output chương trình lấy từ `tests/test_handtrace.cpp` (in cây sau từng bước). Chương trình hiện chỉ chạy A1, A3, A5 và A8; các ví dụ còn lại chỉ có bản vẽ tay. Cột "Đã tự đối chiếu" do người nhóm điền sau khi tự kiểm tra từng bước của sơ đồ (ghi rõ đã tự tính lại bước nào, ví dụ "tự tính lại cả các bước xoay").

| Ví dụ | Cây cuối (bảng tính ở trên) | Output chương trình (cây cuối) | Đã tự đối chiếu (điền) | Khớp? |
|---|---|---|---|---|
| A1 | `20(10,30)` | `20(10,30)` | | |
| A2 | `20(10,30)` | không có trong test_handtrace | | |
| A3 | `20(10,30)` | `20(10,30)` | | |
| A4 | `20(10,30)` | không có trong test_handtrace | | |
| A5 | `30(20(10,25),40(.,50))` | `30(20(10,25),40(.,50))` | | |
| A6 | `30(20(10,.),40(35,50))` | không có trong test_handtrace | | |
| A7 | `7(2(1,4),11(10,15))` | không có trong test_handtrace | | |
| A8 | `10(5,20(15,.))` | `10(5,20(15,.))` | | |

