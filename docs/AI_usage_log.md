# AI Usage Log

Ghi NGAY khi dùng AI (không để dồn). Mỗi dòng là một lần dùng. Cuối tuần 4 đối chiếu với lịch sử commit.

| Ngày | Người | Công cụ | Câu hỏi tóm tắt | Dùng ở đâu (file/mục) | Phần tự sửa / tự kiểm chứng |
<<<<<<< HEAD
<<<<<<< HEAD
|------|-------|---------|-----------------|-----------------------|------------------------------|
|      |       |         |                 |                       |                              |
=======
| 5/12/2026 | Lộc | Claude | Phân tích đề bài, yêu cầu, tổng quan kiến thức và phân chia công việc| docs/note_avl.md (commit 25ee6ec) | Kiểm tra phân công, hạn deadlines và mục tiêu kết quả đề ra mỗi tuần|
|10/12|Phước|Claude|Tạo mã gen dãy zic zac và tạo hoán vị ngẫu nhiên cho dãy có sẵn|gen.h|đã chạy thử và hoạt động tốt, không gây lỗi|
| 10/12/2026 | Lộc | Claude | Sơ đồ code treeStats | src/utils.h (commit 473ac25) | Bổ sung lại treestats dạng lặp, kiểm tra và thêm ghi chú|
Thêm ghi chú lý thuyết AVL và phần tự kiểm tra
| 10/12/2026 | Lộc | Claude | Soạn ghi chú AVL | docs/note_avl.md (commit 25ee6ec) | Thêm ghi chú lý thuyết AVL và phần tự kiểm tra|
| 10/12/2026 | Lộc | Claude | Rà việc tuần 1, tìm lỗi CMake, viết test BST và các bản nháp | CMakeLists.txt, tests/test_bst.cpp, report/01_restatement.md, docs/checklist_yeu_cau.md, docs/AI_usage_log.md | Không |
>>>>>>> feature/ai-log
=======
|---|---|---|---|---|---|
| 05/12/2026 | Lộc | Claude | Phân tích đề bài, yêu cầu, tổng quan kiến thức và phân chia công việc theo tuần | docs/note_avl.md (commit 25ee6ec) | Điều chỉnh bảng phân công cho sát năng lực nhóm 2 người, cắt đầu việc phụ; kiểm tra hạn nộp và mục tiêu từng tuần |
| 10/12/2026 | Phước | Claude | Tạo mã sinh dãy zig-zag và hoán vị ngẫu nhiên cho dãy có sẵn | src/gen.h | Bổ sung sinh dãy tăng dần, giảm dần, cố định seed với `mt19937_64`; đã chạy thử, không phát sinh lỗi |
| 10/12/2026 | Lộc | Claude | Giải thích logic và sơ đồ luồng của `treeStats` | src/utils.h (commit 473ac25) | Tự cài đặt lại `treeStats` dạng lặp để tránh tràn stack; thêm ghi chú; kiểm thử qua tests/test_utils.cpp |
| 10/12/2026 | Lộc | Claude | Soạn ghi chú lý thuyết bất biến AVL, chứng minh cận chiều cao (TAOCP 6.2.3) | docs/note_avl.md (commit 25ee6ec) | Biên tập, diễn đạt lại; thêm phần câu hỏi tự kiểm tra phục vụ review chéo |
| 10/12/2026 | Lộc | Claude | Rà tiến độ Tuần 1, tìm lỗi liên kết CMake, gợi ý khung test BST và các bản nháp | CMakeLists.txt, tests/test_bst.cpp, report/01_restatement.md, docs/checklist_yeu_cau.md, docs/AI_usage_log.md | Tự đối chiếu lỗi CMakeLists.txt; kiểm tra lại test case theo quy ước kỹ thuật (khoá `int`, bỏ qua khoá trùng) |
| 11/12/2026 | ... | Gemini | Chỉnh sửa và trình bày lại báo cáo Tuần 1 và kế hoạch Tuần 2 | Nội dung báo cáo Tuần 1 trên website | Kiểm tra lại toàn bộ nội dung sau khi định dạng, bổ sung ngày tháng, chuyển sang markdown nhập trực tiếp vào website (không đính kèm file) |

## Số giờ thực hiện Tuần 1

| Hạng mục | Lộc | Phước |
|---|---|---|
| Lập trình cá nhân (Lộc: `treeStats`, unit test, ghi chú AVL; Phước: BST dạng lặp, `gen.h`) | 4 giờ | 4 giờ |
| Thống nhất và phân tích đề bài (làm chung) | 3 giờ | 3 giờ |
| Thống nhất link GitHub, cấu trúc repo (làm chung) | 2 giờ | 2 giờ |
| Phân công công việc (làm chung) | 1 giờ | 1 giờ |
| **Tổng** | **10 giờ** | **10 giờ** |

Tổng cả nhóm: 20 giờ.
>>>>>>> 246ee370ba84ae0742995ac92fd44a54b3fc85da
