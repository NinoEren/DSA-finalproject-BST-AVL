# So sánh BST và AVL (trung bình theo n, dist)

| n | dist | BST h | AVL h | BST depth | AVL depth | BST build (ms) | AVL build (ms) | BST search (ms) | AVL search (ms) |
|---:|---|---:|---:|---:|---:|---:|---:|---:|---:|
| 1000 | random | 21.4 | 12.0 | 11.741 | 9.211 | 0.068 | 0.083 | 0.023 | 0.037 |
| 1000 | sorted | 1000.0 | 10.0 | 500.500 | 8.987 | 0.558 | 0.049 | 0.742 | 0.027 |
| 10000 | random | 31.4 | 16.0 | 16.577 | 12.571 | 1.109 | 1.571 | 0.416 | 0.683 |
| 10000 | sorted | 10000.0 | 14.0 | 5000.500 | 12.363 | 113.426 | 0.853 | 136.088 | 0.290 |
| 100000 | random | 40.5 | 20.0 | 21.062 | 15.932 | 16.904 | 25.934 | 7.593 | 12.676 |
| 100000 | sorted | 100000.0 | 17.0 | 50000.500 | 15.690 | 12780.100 | 11.346 | 14962.700 | 4.110 |

- `sorted` (`n = 100.000`): BST suy biến (`h = 100.000`, `build/search` hàng chục giây), AVL giữ `h = 17` và nhanh hơn hàng nghìn lần.
- `random` (`n = 100.000`): AVL thấp hơn về `h` và `depth`, nhưng chậm hơn nhẹ do chi phí xoay.