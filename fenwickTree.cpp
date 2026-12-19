#include <vector>

class FenwickTree {
public:
    explicit FenwickTree(int size) : tree_(size + 1, 0) {}

    // Add delta to the element at index (0-based).
    void add(int index, long long delta) {
        for (int i = index + 1; i < (int)tree_.size(); i += lowestSetBit(i)) {
            tree_[i] += delta;
        }
    }

    // Sum of the first `count` elements, i.e. [0, count).
    long long prefixSum(int count) const {
        long long total = 0;
        for (int i = count; i > 0; i -= lowestSetBit(i)) {
            total += tree_[i];
        }
        return total;
    }

    // Sum of elements in [left, right).
    long long rangeSum(int left, int right) const {
        return prefixSum(right) - prefixSum(left);
    }

private:
    static int lowestSetBit(int i) { return i & -i; }

    // tree_ is 1-indexed internally; tree_[i] holds the sum of a block ending at i.
    std::vector<long long> tree_;
};
