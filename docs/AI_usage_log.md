# AI Usage Log

Ghi NGAY khi dùng AI (không để dồn). Mỗi dòng là một lần dùng. Cuối tuần 4 đối chiếu với lịch sử commit.

| Ngày | Người | Công cụ | Câu hỏi tóm tắt | Dùng ở đâu (file/mục) | Phần tự sửa / tự kiểm chứng | Link commit |
|---|---|---|---|---|---|---|
| 05/12/2026 | Lộc | Claude | Phân tích đề bài, yêu cầu, tổng quan kiến thức và phân chia công việc theo tuần | PHÂN CÔNG NHIỆM VỤ TUẦN TỰ.docx (commit af14d68) | Kiểm tra phân công, hạn deadline và mục tiêu mỗi tuần; điều chỉnh bảng phân công cho sát năng lực nhóm 2 người | [af14d68](https://github.com/NinoEren/DSA-finalproject-BST-AVL/commit/af14d680ae639d8b38775123db664cb716d4a48c) |
| 10/12/2026 | Lộc | Claude | Sơ đồ code treeStats, tạo file test | src/utils.h (commit 473ac25), tests/test_utils.cpp (AI tạo, commit 2789522) | Bổ sung lại treeStats dạng lặp, kiểm tra và thêm ghi chú | [473ac25](https://github.com/NinoEren/DSA-finalproject-BST-AVL/commit/473ac251a3ef874f857883e5a4ae3b6fcd3935d4) [2789522](https://github.com/NinoEren/DSA-finalproject-BST-AVL/commit/2789522c53d00d083224f0cd644c07f6200b3e78) |
| 10/12/2026 | Lộc | Claude | Soạn ghi chú lý thuyết AVL (TAOCP 6.2.3) | docs/note_avl.md (commit 25ee6ec) | Biên tập, diễn đạt lại; thêm phần câu hỏi tự kiểm tra phục vụ review chéo | [25ee6ec](https://github.com/NinoEren/DSA-finalproject-BST-AVL/commit/25ee6ec3af3076627f6e44353bb63292d6d32c98) |
| 10/12/2026 | Lộc | Claude | Rà tiến độ Tuần 1, tìm lỗi liên kết CMake, tạo test BST | CMakeLists.txt, tests/test_bst.cpp (AI tạo 28eb0f9, Lộc sửa 606e29a), docs/AI_usage_log.md | Tự đối chiếu lỗi CMakeLists.txt; kiểm tra lại test case theo quy ước kỹ thuật (khoá int, bỏ qua khoá trùng) | [28eb0f9](https://github.com/NinoEren/DSA-finalproject-BST-AVL/commit/28eb0f9e06bd4a9d6388d0fdb49b0d611572ecb3) [606e29a](https://github.com/NinoEren/DSA-finalproject-BST-AVL/commit/606e29afcd56ced3341a30721032783000b1fabf) |
| 10/12/2026 | Phước | Claude | Tạo mã gen dãy zig-zag và tạo hoán vị ngẫu nhiên cho dãy có sẵn | src/gen.h | Đã chạy thử và hoạt động tốt, không gây lỗi | [454799c](https://github.com/NinoEren/DSA-finalproject-BST-AVL/commit/454799cc1e95b241e44c6be5a19eca7422c690cf) |
| 11/12/2026 | Lộc | Gemini | Chỉnh sửa và trình bày lại báo cáo Tuần 1 và kế hoạch Tuần 2 | Nội dung báo cáo Tuần 1 trên website | Kiểm tra lại toàn bộ nội dung sau khi định dạng, bổ sung ngày tháng, chuyển sang markdown nhập trực tiếp vào website (không đính kèm file) | — |
| 14/12/2026 | Lộc | Claude | Hỏi tuần 2 cần làm gì, đối chiếu báo cáo tuần 1, kế hoạch và rubric | Kế hoạch làm việc tuần 2 (không có code) | Kiểm tra tiến độ làm việc tuần 2 và những việc chưa làm ở tuần 1 | — |
| 14/12/2026 | Lộc | Claude | Hỏi cách xử lý merge conflict và stash trong git | Lệnh git trong terminal, không có code trong repo | Chạy git status, git log, git stash show và đọc output trước khi làm tiếp; sửa conflict | — |
| 14/12/2026 | Lộc | Claude | Xin khung avl.h và thứ tự commit | src/avl/avl.h (khung AI: ff602d3; bước 1 đến 4: 20ecae7, 0316d44, 3a5e346), tests/test_avl_node.cpp | Khung do AI tạo, tự gõ thân hàm; đã vẽ tay rotateRight trên cây 30(20(10)) trước khi gõ; ctest: xanh, không lỗi | [ff602d3](https://github.com/NinoEren/DSA-finalproject-BST-AVL/commit/ff602d3ebcbcef23655c2b8676f30767315b8d04) [20ecae7](https://github.com/NinoEren/DSA-finalproject-BST-AVL/commit/20ecae7050f18aa63f55e898cbca6c1c758a437f) [0316d44](https://github.com/NinoEren/DSA-finalproject-BST-AVL/commit/0316d4417146aabaaff2d915453ab484faa2bf62) [3a5e346](https://github.com/NinoEren/DSA-finalproject-BST-AVL/commit/3a5e346548d9499e409edcc465ff75abcc79e981) |
| 14/12/2026 | Lộc | Claude | Đối chiếu commit với AI usage log, hỏi cách dọn nhánh, sửa lại log | docs/AI_usage_log.md, nhánh git (không có code) | Kiểm tra lại commit hash và tên file trước khi commit | — |
| 14/12/2026 | Phước | Claude | Tạo code kiểm thứ tự BST và size và duyệt postorder, tính lại chiều cao từng nút | src/check.h | Kiểm tra lại code hoạt động và bổ sung thư viện còn thiếu | [94ee22c](https://github.com/NinoEren/DSA-finalproject-BST-AVL/commit/94ee22cdf56bc409ce0d46a878a00001e0c3a109) |
| 17/12/2026 | Lộc | Claude | Xin khung printTree dạng ngoặc lồng | src/print.h, tests/test_avl_node.cpp (commit 272bb67) | AI chỉ cho khung hàm rỗng; mình tự viết thân hàm. Đối chiếu output với cây vẽ tay A1 và A5, khớp. | [272bb67](https://github.com/NinoEren/DSA-finalproject-BST-AVL/commit/272bb67cb8f2ffb7260871d1323486df7f06ae0e) |
| 17/12/2026 | Lộc | Claude | Xin khung benchmark 4 tổ hợp BST/AVL × random/sorted | src/bench.cpp (AI: 53b06d1; sửa: 588e247) | Tự viết phần đo thời gian và xuất CSV theo đúng cột quy ước. Chạy n = 1.000, height đo bằng treeStats: random BST 21, AVL 12; sorted BST 1000, AVL 10. | [53b06d1](https://github.com/NinoEren/DSA-finalproject-BST-AVL/commit/53b06d129f497e24779491a2080d2e27926ef34c) [588e247](https://github.com/NinoEren/DSA-finalproject-BST-AVL/commit/588e247132b533aab06e8b9f60a12ec0642f95fc) |
| 17/12/2026 | Lộc | Claude | Hỏi cách build bằng CMake trên Windows (lỗi đường dẫn có dấu) | Không có code trong repo | Chuyển repo sang đường dẫn không dấu, build lại; ctest xanh. | — |
| 17/12/2026 | Lộc | Claude | Xin khung test_handtrace.cpp in cây từng bước cho A1, A3, A5, A8 | tests/test_handtrace.cpp (chưa được push ngày 17/12, viết lại ngày 24/12) | Bổ sung code vào khung AI tạo, kiểm tra và chỉnh sửa bản nháp Self-Explanation AVL | — |
| 17/12/2026 | Lộc | Gemini | Hoàn thiện test_handtrace.cpp, giải thích bench runner/nhiệm vụ Tuần 2 và xử lý merge/build/ctest trên main | tests/test_handtrace.cpp, lệnh git/CMake trên main | Đối chiếu ký hiệu nút rỗng của print.h, gắn checkInvariant khi có trên main, xác nhận MERGE_MSG/merge nhánh và kiểm tra build/ctest/push lên main | — |
| 17/12/2026 | Phước | Claude | Tạo code kiểm tra đối chứng với std::set: cùng dãy thao tác ngẫu nhiên, so kết quả bool và inorder, cho BST (từ ngày 3) và AVL (khi erase xong). | tests/test_oracle.cpp | Đối chiếu tên file và vị trí file, sửa đổi để chạy được, test đã chạy ổn định | [d2c6265](https://github.com/NinoEren/DSA-finalproject-BST-AVL/commit/d2c62659089de39ef0964390895cdd67a8bcb86e) |
| 17/12/2026 | Phước | Claude | Tạo code kiểm tra ngẫu nhiên ≥ 10⁴ thao tác xen kẽ insert/erase (nhiều seed; khoảng khoá nhỏ để có nhiều khoá trùng và xoá hụt), assert(checkInvariant) sau MỖI thao tác; ghi max số lần xoay trong một lần erase; chạy kèm ASan/UBSan. | tests/test_avl_invariant.cpp | Đối chiếu tên file và vị trí file, sửa đổi để chạy được, test đã chạy ổn định | [97aafe9](https://github.com/NinoEren/DSA-finalproject-BST-AVL/commit/97aafe990af0a0791bd63c6e74c3280fc1751a8b) |
| 24/12/2026 | Lộc | Claude | Viết lại test_handtrace.cpp còn thiếu, tìm lỗi build ở test_oracle.cpp, hướng dẫn git/PR | tests/test_handtrace.cpp, tests/test_oracle.cpp | AI khung test_handtrace.cpp và chỉ ra dòng include sai; Lộc fix, chạy chương trình, xem output A1, A3, A5, A8 | [1e08b85](https://github.com/NinoEren/DSA-finalproject-BST-AVL/commit/1e08b85718c7819d278bba5b78b69bb7e4512c30) [22beb90](https://github.com/NinoEren/DSA-finalproject-BST-AVL/commit/22beb90084a60c10821603127f3b45d85b55a525) |
| 24/12/2026 | Lộc | Claude | Mở rộng bench runner: n = 1k/10k/100k, seed 0-9, --quick, cột commit/flags | src/bench.cpp | AI viết code; Lộc build, fix và chạy, results.csv đủ 66 dòng số liệu | [a81e141](https://github.com/NinoEren/DSA-finalproject-BST-AVL/commit/a81e1412e553f46d12e6ce1e09d516041902894d) |
| 24/12/2026 | Lộc | Claude | Xin khung test_edge.cpp | tests/test_edge.cpp | AI viết khung; Lộc build, chạy test và kiểm tra output | [946394e](https://github.com/NinoEren/DSA-finalproject-BST-AVL/commit/946394e) [746183e](https://github.com/NinoEren/DSA-finalproject-BST-AVL/commit/746183e) |
| 24/12/2026 | Lộc | Claude | Hỏi vì sao AVL search chậm hơn BST | src/avl/avl.h (search) | Lộc chạy code, passed | [95f679d](https://github.com/NinoEren/DSA-finalproject-BST-AVL/commit/95f679dbc4fed39b93a12069294582f83abe9694) |
| 24/12/2026 | Lộc | Claude | Vẽ sơ đồ 4 ca xoay và ca erase bf=0 | report/figures/rotations (gồm draw_rotations.py) | AI viết script và tạo hình; Lộc đối chiếu với avl.h | [0aa4f52](https://github.com/NinoEren/DSA-finalproject-BST-AVL/commit/0aa4f52ae1b6129a11341d556bfe4e598c4d9f2d) |
| 24/12/2026 | Lộc | Claude | AI viết khung phân tích độ phức tạp | report/04_complexity.md | Lộc hoàn thiện nháp phân tích độ phức tạp | [3724284](https://github.com/NinoEren/DSA-finalproject-BST-AVL/commit/372428465b123953dd1fdd4237f3073589418b42) [2aff7ad](https://github.com/NinoEren/DSA-finalproject-BST-AVL/commit/2aff7ad4526203ab88a0f6d62d77b1269f973f68) |
| 24/12/2026 | Phước | Claude | AI viết Tổng hợp bảng và biểu đồ (matplotlib, trục log): chiều cao, độ sâu tìm kiếm TB, thời gian build/search; AVL và BST cùng một hình | report/figures/table.md | Phước kiểm tra lại đúng kết quả các test chưa | [345956a](https://github.com/NinoEren/DSA-finalproject-BST-AVL/commit/345956a01700422d7981a4010a4fc0d27e56537b) |
| 25/12/2026 | Lộc | Claude | Bảng số liệu lệch results.csv, xin script sinh bảng | scripts/make_table.py, report/figures/table.md | Chạy script, đối chiếu số với results.csv | [47e045e](https://github.com/NinoEren/DSA-finalproject-BST-AVL/commit/47e045e) [fa8dd1a](https://github.com/NinoEren/DSA-finalproject-BST-AVL/commit/fa8dd1adcd2e9fa070b09688b3063efc0a78a286) |
| 25/12/2026 | Lộc | Claude | Đối chiếu lý thuyết – thực nghiệm | report/04_complexity.md, mục 7 | AI lập bảng và viết nháp nhận xét; Lộc đối chiếu số với results.csv và chỉnh lại | [fff275a](https://github.com/NinoEren/DSA-finalproject-BST-AVL/commit/fff275a451cb74fdad38bf60f9df4bdd908d9952) |
| 25/12/2026 | Lộc | Claude | Soạn mục 6, 7 Self-Explanation AVL | docs/self_explanation_avl.md | AI soạn từ log và kết quả test; Lộc kiểm tra lại | [fff275a](https://github.com/NinoEren/DSA-finalproject-BST-AVL/commit/fff275a451cb74fdad38bf60f9df4bdd908d9952) |
| 25/12/2026 | Lộc | Claude | Giải thích 4 ca xoay (yêu cầu 5) | report/03_selfexp_req5.md | AI viết nháp; Lộc đối chiếu với avl.h và chỉnh sửa | [5abd509](https://github.com/NinoEren/DSA-finalproject-BST-AVL/commit/5abd5098ba9b5ace8d5d997a390b5abe2b12d935) |
| 25/12/2026 | Lộc | Claude | Viết Problem restatement | report/01_restatement.md | AI viết nháp; Lộc đối chiếu với đề và chỉnh | [ea52c38](https://github.com/NinoEren/DSA-finalproject-BST-AVL/commit/ea52c38604ba07e17fef6cf988df6da8a7f50c92) |
| 25/12/2026 | Lộc | Claude | Viết báo cáo tuần 3 và kế hoạch tuần 4 | Nội dung báo cáo Tuần 3 trên website | Kiểm tra lại toàn bộ nội dung sau khi định dạng, bổ sung ngày tháng, chuyển sang markdown nhập trực tiếp vào website (không đính kèm file) | — |
| 31/12/2026 | Lộc | Claude | Vẽ biểu đồ so sánh BST/AVL từ results.csv | scripts/make_charts.py, report/figures/height.png, report/figures/avg_depth.png | AI viết script và tạo hình; Lộc chạy lại script, đối chiếu số trên hình với bảng số liệu | [229e25f](https://github.com/NinoEren/DSA-finalproject-BST-AVL/commit/229e25f) |
| 01/01/2027 | Lộc | Claude | Hoàn thiện phần còn thiếu trước khi nộp | report/02_design.md, docs/05_test_evidence.md, docs/06_evaluation.md, tests/test_avl_large.cpp, report/report.md | AI viết Design và test_avl_large, sửa phần Test evidence và Đánh giá của Phước, chạy test và ghi log | — |
| 01/01/2027 | Lộc | Claude | Vẽ hình minh hoạ A1, A3, A5, A8 từ output test_handtrace | scripts/draw_traces.py, report/figures/trace_*.png | AI viết script và tạo hình (không phải bản tính tay) | — |
| 01/01/2027 | Lộc | Claude | Soạn báo cáo tiến độ tuần 4, đối chiếu đồ án với rubric | Báo cáo tuần 4 trên web | AI soạn nháp từ lịch sử commit và ước tính số giờ; Lộc đọc lại trước khi nộp | — |
| 01/01/2027 | Lộc | Claude | Lập bảng yêu cầu → code và liên hệ đề cương | docs/07_mapping.md, report/report.md, report/report.pdf | AI soạn bảng và ráp lại PDF | — |
| 01/01/2027 | Lộc | Claude | Đánh giá đồ án, đo lại thời gian, sửa báo cáo | src/bench.cpp, scripts/bench_median.py, report/report.md, docs/ | Claude viết code và đoạn văn; Lộc build, chạy benchmark 10 lượt, check kỹ lại | — |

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
| Tính tay ví dụ A1, A3, A5, A8 (Phước tính, Lộc chạy chương trình đối chiếu) | 1 giờ | 1 giờ |
| Viết nháp Self-Explanation (Lộc: yêu cầu 2 – AVL; Phước: yêu cầu 1 – BST) | 0.5 giờ | 0.5 giờ |
| Review chéo cuối tuần (làm chung) | 1 giờ | 1 giờ |
| Dọn nợ Tuần 1, xử lý git và AI Usage Log (làm chung) | 2 giờ | 2 giờ |
| **Tổng** | **10.5 giờ** | **10.5 giờ** |

Tổng cả nhóm: 21 giờ.

## Số giờ thực hiện Tuần 3

| Hạng mục | Lộc | Phước |
|---|---|---|
| Lập trình cá nhân (Lộc: bench runner, `test_edge`, sửa `search` AVL; Phước: chạy benchmark, test stack BST) | 5 giờ | 5 giờ |
| Sơ đồ, số liệu và phân tích (Lộc: sơ đồ 4 ca xoay, nháp độ phức tạp; Phước: bảng số liệu) | 3.5 giờ | 3.5 giờ |
| Review chéo cuối tuần (làm chung) | 1 giờ | 1 giờ |
| Xử lý git, merge PR và AI Usage Log (làm chung) | 2 giờ | 2 giờ |
| **Tổng** | **11.5 giờ** | **11.5 giờ** |

Tổng cả nhóm: 23 giờ.

## Số giờ thực hiện Tuần 4

| Hạng mục (giờ ước tính) | Lộc | Phước |
|---|---|---|
| Lập trình và kiểm thử | 3 giờ | 2 giờ |
| Viết báo cáo và biểu đồ | 5 giờ | 6 giờ |
| Review chéo | 1 giờ | 1 giờ |
| Xử lý git, merge PR, AI Usage Log | 3 giờ | 1 giờ |
| **Tổng** | **12 giờ** | **10 giờ** |

Tổng cả nhóm: 22 giờ.