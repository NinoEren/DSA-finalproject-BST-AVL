#pragma once
#include <cstddef>
#include <utility>
#include <vector>

struct TreeStats {
    std::size_t size = 0;
    int height = 0;                     // cây rỗng = 0
    unsigned long long totalDepth = 0;  // gốc ở độ sâu 1
    double avgDepth() const {
        // TODO 1: trả về totalDepth / size. Chú ý: size = 0 thì trả về gì? Chia số nguyên có sao không?
        return 0.0;
    }
};

template <class Node>
TreeStats treeStats(const Node* root) {
    TreeStats s;
    std::vector<std::pair<const Node*, int>> st;   // (nút, độ sâu)

    // TODO 2: đưa gốc vào stack với độ sâu bao nhiêu? Nếu root là nullptr thì sao?

    while (!st.empty()) {
        // TODO 3: lấy phần tử trên cùng của stack ra (đọc nút và độ sâu, rồi pop)

        // TODO 4: cập nhật s.size và s.totalDepth

        // TODO 5: cập nhật s.height (gợi ý: height = độ sâu lớn nhất đã gặp)

        // TODO 6: đưa con trái và con phải (nếu có) vào stack, độ sâu của chúng là bao nhiêu?
    }
    return s;
}