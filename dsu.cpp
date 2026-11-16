struct DSU {
    vector<int> parent, size;
    int components;

public:
    DSU(int n) : parent(n), size(n, 1), components(n) {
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
        if (size[px] < size[py]) swap(px, py);
        parent[py] = px;
        size[px] += size[py];
        --components;
        return true;
    }

    bool connected(int x, int y) { return find(x) == find(y); }
    int getSize(int x) { return size[find(x)]; }
    int countComponents() { return components; }
};

struct ParityDSU {
    vector<int> p, sz, par;    // par[x] = parity of x relative to p[x]
    int components;

    ParityDSU(int n) : p(n), sz(n, 1), par(n, 0), components(n) {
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
        if (sz[ra] < sz[rb]) { swap(ra, rb); swap(pa, pb); }  // smaller under larger
        p[rb] = ra;
        par[rb] = pa ^ pb ^ d;  // makes parity(a)^parity(b) == d
        sz[ra] += sz[rb];
        --components;
        return true;
    }

    // -1 = unknown, else 0/1
    int query(int a, int b) {
        if (find(a) != find(b)) return -1;
        return par[a] ^ par[b];
    }

    bool connected(int a, int b) { return find(a) == find(b); }
    int getSize(int x) { return sz[find(x)]; }
    int countComponents() { return components; }
};
