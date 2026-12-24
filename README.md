# Binary Search Trees vs. Balanced Trees (AVL)

Đồ án cuối kỳ môn Cấu trúc dữ liệu và giải thuật (DASA240179E_01FIE)
GVHD: Huỳnh Xuân Phụng

Nhóm: Bùi Tấn Lộc (25110037), Lê Tấn Phước (25110053)

## Mô tả
Cài đặt BST thường (dạng lặp) và cây AVL, đo thực nghiệm chiều cao
và độ sâu tìm kiếm trung bình trên dữ liệu ngẫu nhiên và đã sắp xếp
(n = 1.000 / 10.000 / 100.000).

## Cấu trúc thư mục
- `src/`     mã nguồn (BST, AVL, tiện ích, bench)
- `tests/`   các test (assert luôn bật)
- `scripts/` script Python vẽ biểu đồ
- `docs/`    quy ước, ghi chú, AI Usage Log, ví dụ tính tay
- `report/`  các phần của báo cáo và hình vẽ

## Yêu cầu môi trường
- Trình biên dịch C++17 (g++ hoặc clang >= 11, hoặc MSVC)
- CMake >= 3.16
- - Phiên bản thực tế đã dùng: g++ <phiên bản> (MSYS2 ucrt64), CMake <phiên bản>, Windows

## Build và chạy
```
cmake -S . -B build
cmake --build build
```

## Chạy test
```
cd build
ctest --output-on-failure
```

## Chạy benchmark (sẽ bổ sung khi có bench.cpp)
```
./build/bench --quick    # chạy nhanh với n nhỏ
./build/bench            # chạy đầy đủ
```

## Quy ước
Xem `docs/design.md`.
