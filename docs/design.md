# Quy ước kỹ thuật (chốt từ ngày 1)

| Hạng mục | Quy ước |
|----------|---------|
| Chuẩn / công cụ | C++17, g++ hoặc clang >= 11 (hoặc MSVC), CMake >= 3.16 |
| Kiểu khoá | int. BST, AVL và std::set (oracle) dùng cùng phép so sánh |
| Khoá trùng | Bỏ qua: insert trả false, cây không đổi |
| Chiều cao | Số nút trên đường dài nhất từ gốc xuống lá. Rỗng = 0, một nút = 1 |
| Độ sâu nút | Số nút trên đường từ gốc đến nút đó (gốc = 1) |
| Độ sâu tìm kiếm TB | totalDepth / n, chỉ tính tìm thành công, mỗi khoá một lần |
| Cách đo | treeStats dạng lặp, tính lại từ cấu trúc cây, KHÔNG dùng height lưu trong node |
| Dữ liệu ngẫu nhiên | Hoán vị của 1..n bằng mt19937_64, seed 0-9, ghi seed vào CSV |
| Dữ liệu sắp xếp | 1..n tăng dần |
| Đo thời gian | steady_clock; tách build và search; -O2, tắt assert |
| Assert trong test | Không đặt NDEBUG; file test có #ifdef NDEBUG #error |
| Stack | BST hoàn toàn dạng lặp; AVL dùng đệ quy |
| Git | main + nhánh theo việc; người kia review trước khi merge |

### Quy ước đếm xoay
- Bộ đếm `RotationStats` ghi số lần **cân bằng lại** theo loại ca: LL, RR, LR, RL.
- Một ca LR hoặc RL tính là **1** lần, dù về mặt cơ học gồm 2 phép xoay đơn.
- Đếm riêng cho insert (`insertRotations`) và erase (`eraseRotations`).
- Với dữ liệu tăng dần chỉ phát sinh ca RR, nên số lần xoay = n − chiều cao
  (kiểm tra bằng bảng sanity Mục 12).
