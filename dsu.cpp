class DSU {
    vector<int> parent, size_;
    int components;

public:
    DSU(int n) : parent(n), size_(n, 1), components(n) {
        iota(parent.begin(), parent.end(), 0);
    }

    int find(int x) {
        if (parent[x] != x)
            parent[x] = find(parent[x]);
        return parent[x];
    }

    bool unite(int x, int y) {
        int px = find(x), py = find(y);
        if (px == py) return false;
        if (size_[px] < size_[py]) swap(px, py);
        parent[py] = px;
        size_[px] += size_[py];
        --components;
        return true;
    }

    bool connected(int x, int y) { return find(x) == find(y); }
    int getSize(int x) { return size_[find(x)]; }
    int countComponents() { return components; }
};

struct ParityDSU {
    vector<int> p, rnk, par;   // par[x] = parity of x relative to p[x]
    ParityDSU(int n) : p(n), rnk(n, 0), par(n, 0) {
        iota(p.begin(), p.end(), 0);
    }
    // returns root; afterwards par[x] = parity of x relative to root
    int find(int x) {
        if (p[x] == x) return x;
        int r = find(p[x]);
        par[x] ^= par[p[x]];   // p[x] already points at r with its full parity
        return p[x] = r;
    }
    // add constraint: parity(a) XOR parity(b) == d
    // returns false on contradiction
    bool unite(int a, int b, int d) {
        int ra = find(a), rb = find(b);
        int pa = par[a], pb = par[b];
        if (ra == rb) return (pa ^ pb) == d;
        if (rnk[ra] < rnk[rb]) { swap(ra, rb); swap(pa, pb); }
        p[rb] = ra;
        par[rb] = pa ^ pb ^ d;   // makes parity(a)^parity(b) == d
        if (rnk[ra] == rnk[rb]) rnk[ra]++;
        return true;
    }
    // -1 = unknown, else 0/1
    int query(int a, int b) {
        if (find(a) != find(b)) return -1;
        return par[a] ^ par[b];
    }
};
