template <class Tree>
void runOne(std::ostream& out, const std::string& treeName, const std::string& dist,
            int n, std::uint64_t seed, const std::vector<int>& keys,
            const std::string& commit) {
    Tree t;
    // TODO 1: do buildMs (insert tat ca keys)
    // TODO 2: do searchMs (search tat ca keys, cong vao found)
    // TODO 3: neu found != keys.size() thi bao loi va return
    // TODO 4: goi treeStats(t.root())
    // TODO 5: ghi 1 dong CSV: tree,dist,n,seed,height,avg_depth,
    //         build_ms,search_ms,rotations,commit,flags
}

int main(int argc, char** argv) {
    bool quick = false;
    std::string commit = "unknown";
    // TODO 6: doc tham so --quick va --commit <hash> tu argv

    // TODO 7: mo file (quick: results_quick.csv, con lai: results.csv), ghi header

    // TODO 8: sizes = quick ? {1000} : {1000, 10000, 100000}
    // TODO 9: voi moi n:
    //           random: seed 0..9 (quick: 0..1), chay BST va AVLTree
    //           sorted: chay 1 lan, seed = 0, chay BST va AVLTree

    std::cerr << "bench.cpp chua hoan thien\n";
    return 1;   // TODO 10: doi thanh 0 khi xong
}