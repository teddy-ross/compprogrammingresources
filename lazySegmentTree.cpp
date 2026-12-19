#include <vector>
#include <climits>
#include <algorithm>

class LazySegmentTree {
public:
    struct Summary {
        long long sum = 0;
        long long min = LLONG_MAX;  // these defaults are the identity for an empty range
    };

    explicit LazySegmentTree(const std::vector<long long>& values)
        : size_(values.size()), nodes_(4 * size_), pendingAdd_(4 * size_, 0) {
        if (size_ > 0) build(1, 0, size_, values);
    }

    // Add delta to every element in [left, right).
    void rangeAdd(int left, int right, long long delta) {
        rangeAdd(1, 0, size_, left, right, delta);
    }

    // Sum and min of elements in [left, right).
    Summary query(int left, int right) {
        return query(1, 0, size_, left, right);
    }

private:
    int size_;
    std::vector<Summary> nodes_;          // nodes_[node] summarizes that node's range
    std::vector<long long> pendingAdd_;   // added to the whole node, not yet pushed to children

    static Summary combine(const Summary& a, const Summary& b) {
        return {a.sum + b.sum, std::min(a.min, b.min)};
    }

    // Apply "add delta to every element" to a whole node in O(1),
    // and remember it so the children can be updated later if needed.
    void applyAdd(int node, int nodeLeft, int nodeRight, long long delta) {
        nodes_[node].sum += delta * (nodeRight - nodeLeft);
        nodes_[node].min += delta;
        pendingAdd_[node] += delta;
    }

    // Before visiting a node's children, hand down any pending update.
    void pushDown(int node, int nodeLeft, int nodeRight) {
        if (pendingAdd_[node] == 0) return;
        int mid = nodeLeft + (nodeRight - nodeLeft) / 2;
        applyAdd(2 * node,     nodeLeft, mid,       pendingAdd_[node]);
        applyAdd(2 * node + 1, mid,      nodeRight, pendingAdd_[node]);
        pendingAdd_[node] = 0;
    }

    void build(int node, int nodeLeft, int nodeRight, const std::vector<long long>& values) {
        if (nodeRight - nodeLeft == 1) {
            nodes_[node] = {values[nodeLeft], values[nodeLeft]};
            return;
        }
        int mid = nodeLeft + (nodeRight - nodeLeft) / 2;
        build(2 * node,     nodeLeft, mid,       values);
        build(2 * node + 1, mid,      nodeRight, values);
        nodes_[node] = combine(nodes_[2 * node], nodes_[2 * node + 1]);
    }

    void rangeAdd(int node, int nodeLeft, int nodeRight, int left, int right, long long delta) {
        bool noOverlap = right <= nodeLeft || nodeRight <= left;
        if (noOverlap) return;

        bool fullyCovered = left <= nodeLeft && nodeRight <= right;
        if (fullyCovered) {
            applyAdd(node, nodeLeft, nodeRight, delta);
            return;
        }

        pushDown(node, nodeLeft, nodeRight);
        int mid = nodeLeft + (nodeRight - nodeLeft) / 2;
        rangeAdd(2 * node,     nodeLeft, mid,       left, right, delta);
        rangeAdd(2 * node + 1, mid,      nodeRight, left, right, delta);
        nodes_[node] = combine(nodes_[2 * node], nodes_[2 * node + 1]);
    }

    Summary query(int node, int nodeLeft, int nodeRight, int left, int right) {
        bool noOverlap = right <= nodeLeft || nodeRight <= left;
        if (noOverlap) return Summary{};

        bool fullyCovered = left <= nodeLeft && nodeRight <= right;
        if (fullyCovered) return nodes_[node];

        pushDown(node, nodeLeft, nodeRight);
        int mid = nodeLeft + (nodeRight - nodeLeft) / 2;
        return combine(query(2 * node,     nodeLeft, mid,       left, right),
                       query(2 * node + 1, mid,      nodeRight, left, right));
    }
};
