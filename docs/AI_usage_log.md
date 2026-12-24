# AI Usage Log

Ghi NGAY khi dùng AI (không để dồn). Mỗi dòng là một lần dùng. Cuối tuần 4 đối chiếu với lịch sử commit.

| Ngày | Người | Công cụ | Câu hỏi tóm tắt | Dùng ở đâu (file/mục) | Phần tự sửa / tự kiểm chứng | Link commit |
|------|-------|---------|-----------------|-----------------------|------------------------------|
| 05/12/2026 | Lộc | Claude | Phân tích đề bài, yêu cầu, tổng quan kiến thức và phân chia công việc theo tuần | PHÂN CÔNG NHIỆM VỤ TUẦN TỰ.docx (commit af14d68) | Kiểm tra phân công, hạn deadline và mục tiêu mỗi tuần; điều chỉnh bảng phân công cho sát năng lực nhóm 2 người |
| 10/12/2026 | Lộc | Claude | Sơ đồ code treeStats, tạo file test | src/utils.h (commit 473ac25), tests/test_utils.cpp (AI tạo, commit 2789522) | Bổ sung lại treeStats dạng lặp, kiểm tra và thêm ghi chú |
| 10/12/2026 | Lộc | Claude | Soạn ghi chú lý thuyết AVL (TAOCP 6.2.3) | docs/note_avl.md (commit 25ee6ec) | Biên tập, diễn đạt lại; thêm phần câu hỏi tự kiểm tra phục vụ review chéo |
| 10/12/2026 | Lộc | Claude | Rà tiến độ Tuần 1, tìm lỗi liên kết CMake, tạo test BST | CMakeLists.txt, tests/test_bst.cpp (AI tạo 28eb0f9, Lộc sửa 606e29a), docs/AI_usage_log.md | Tự đối chiếu lỗi CMakeLists.txt; kiểm tra lại test case theo quy ước kỹ thuật (khoá int, bỏ qua khoá trùng) |
| 10/12/2026 | Phước | Claude | Tạo mã gen dãy zig-zag và tạo hoán vị ngẫu nhiên cho dãy có sẵn | src/gen.h | Đã chạy thử và hoạt động tốt, không gây lỗi | https://github.com/NinoEren/DSA-finalproject-BST-AVL/commit/454799cc1e95b241e44c6be5a19eca7422c690cf |
| 11/12/2026 | Lộc | Gemini | Chỉnh sửa và trình bày lại báo cáo Tuần 1 và kế hoạch Tuần 2 | Nội dung báo cáo Tuần 1 trên website | Kiểm tra lại toàn bộ nội dung sau khi định dạng, bổ sung ngày tháng, chuyển sang markdown nhập trực tiếp vào website (không đính kèm file) |
| 14/12/2026 | Lộc | Claude | Hỏi tuần 2 cần làm gì, đối chiếu báo cáo tuần 1, kế hoạch và rubric | Kế hoạch làm việc tuần 2 (không có code) | Kiểm tra tiến độ làm việc tuần 2 và những việc chưa làm ở tuần 1 |
| 14/12/2026 | Lộc | Claude | Hỏi cách xử lý merge conflict và stash trong git | Lệnh git trong terminal, không có code trong repo | Chạy git status, git log, git stash show và đọc output trước khi làm tiếp; sửa conflict |
| 14/12/2026 | Lộc | Claude | Xin khung avl.h và thứ tự commit | src/avl/avl.h (khung AI: ff602d3; bước 1 đến 4: 20ecae7, 0316d44, 3a5e346), tests/test_avl_node.cpp | Khung do AI tạo, tự gõ thân hàm; đã vẽ tay rotateRight trên cây 30(20(10)) trước khi gõ; ctest: xanh, không lỗi |
| 14/12/2026 | Lộc | Claude | Đối chiếu commit với AI usage log, hỏi cách dọn nhánh, sửa lại log | docs/AI_usage_log.md, nhánh git (không có code) | Kiểm tra lại commit hash và tên file trước khi commit |
| 14/12/2026 | Phước | Claude | Tạo code kiểm thứ tự BST và size và duyệt postorder, tính lại chiều cao từng nút| src/check.h | Kiểm tra lại code hoạt động và bổ sung thư viện còn thiếu | https://github.com/NinoEren/DSA-finalproject-BST-AVL/commit/94ee22cdf56bc409ce0d46a878a00001e0c3a109 |
| 17/12/2026 | Lộc | Claude | Xin khung printTree dạng ngoặc lồng | src/avl/avl.h (khung AI: ‹hash›; hoàn thiện: ‹hash›) | AI chỉ cho khung hàm rỗng; mình tự viết thân hàm. Đối chiếu output với cây vẽ tay A1 và A5, khớp. |
| 17/12/2026 | Lộc | Claude | Xin khung benchmark 4 tổ hợp BST/AVL × random/sorted | src/bench.cpp (AI: ‹hash›; sửa: ‹hash›) | Tự viết phần đo thời gian và xuất CSV theo đúng cột quy ước. Chạy n = 1.000, so height với treeStats: ‹kết quả›.
| 17/12/2026 | Lộc | Claude | Hỏi cách build bằng CMake trên Windows (lỗi đường dẫn có dấu) | Không có code trong repo | Chuyển repo sang đường dẫn không dấu, build lại; ctest xanh. |
| 17/12/2026 | Lộc | Claude | Xin khung test_handtrace.cpp in cây từng bước cho A1, A3, A5, A8 | tests/test_handtrace.cpp (AI: ‹hash›) | Bổ sung code vào khung AI tạo, kiểm tra và chỉnh sửa bản nháp Self-Explanation AVL |
| 17/12/2026 | Lộc | Gemini | Hoàn thiện test_handtrace.cpp, giải thích bench runner/nhiệm vụ Tuần 2 và xử lý merge/build/ctest trên main | tests/test_handtrace.cpp, lệnh git/CMake trên main | Đối chiếu ký hiệu nút rỗng của print.h, gắn checkInvariant khi có trên main, xác nhận MERGE_MSG/merge nhánh và kiểm tra build/ctest/push lên main |
| 17/12/2026 | Phước | Claude | Tạo code kiểm tra đối chứng với std::set: cùng dãy thao tác ngẫu nhiên, so kết quả bool và inorder, cho BST (từ ngày 3) và AVL (khi erase xong). | tests/test_oracle.cpp | Đối chiếu tên file và vị trí file, sửa đổi để chạy được, test đã chạy ổn định | https://github.com/NinoEren/DSA-finalproject-BST-AVL/commit/d2c62659089de39ef0964390895cdd67a8bcb86e |
| 17/12/2026 | Phước | Claude | Tạo code kiểm tra ngẫu nhiên ≥ 10⁴ thao tác xen kẽ insert/erase (nhiều seed; khoảng khoá nhỏ để có nhiều khoá trùng và xoá hụt), assert(checkInvariant) sau MỖI thao tác; ghi max số lần xoay trong một lần erase; chạy kèm ASan/UBSan. | tests/test_avl_invariant.cpp | Đối chiếu tên file và vị trí file, sửa đổi để chạy được, test đã chạy ổn định | https://github.com/NinoEren/DSA-finalproject-BST-AVL/commit/97aafe990af0a0791bd63c6e74c3280fc1751a8b |


## Số giờ thực hiện Tuần 1

| Hạng mục | Lộc | Phước |
|---|---|---|
| Lập trình cá nhân (Lộc: `treeStats`, unit test, ghi chú AVL; Phước: BST dạng lặp, `gen.h`) | 4 giờ | 4 giờ |
| Thống nhất và phân tích đề bài (làm chung) | 3 giờ | 3 giờ |
| Thống nhất link GitHub, cấu trúc repo (làm chung) | 2 giờ | 2 giờ |
| Phân công công việc (làm chung) | 1 giờ | 1 giờ |
| **Tổng** | **10 giờ** | **10 giờ** |

Tổng cả nhóm: 20 giờ.

## Số giờ thực hiện Tuần 2

| Hạng mục | Lộc | Phước |
|---|---|---|
| Lập trình cá nhân (Lộc: hiểu thuật toán AVL, vẽ và chạy tay, `avl.h` bước 1–4, unit test; Phước: `checkInvariant`, `test_oracle`, `test_avl_invariant`) | 6 giờ | 6 giờ |
| Tính tay ví dụ A1, A3, A5, A8 (Phước tính, Lộc chạy chương trình đối chiếu) | 1 giờ | [điền giờ] giờ |
| Viết nháp Self-Explanation (Lộc: yêu cầu 2 – AVL; Phước: yêu cầu 1 – BST) | 0.5 giờ | [điền giờ] giờ |
| Review chéo cuối tuần (làm chung) | 3 giờ | 3 giờ |
| Dọn nợ Tuần 1, xử lý git và AI Usage Log (làm chung) | 2 giờ | 2 giờ |
| **Tổng** | ** giờ** | **[điền tổng] giờ** |

Tổng cả nhóm: [điền tổng cả nhóm] giờ.