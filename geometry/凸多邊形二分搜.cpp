#include <bits/stdc++.h>
using namespace std;

const double EPS = 1e-9;

inline int sgn(double x) {
    if (fabs(x) < EPS) return 0;
    return x > 0 ? 1 : -1;
}

// 這邊要放point
//+,-,point *,/,double *,^,==

struct Line {
    Point a, b;
    Line(Point a = Point(), Point b = Point()) : a(a), b(b) {}
};

struct Convex {
    int n;
    vector<Point> A;            // 頂點逆時針排列 (以 min pair(x,y) 為首)
    vector<Point> V;            // 各邊向量 V[i] = A[(i+1)%n] - A[i]
    vector<Point> lower, upper; // 下凸包 (x遞增)、上凸包 (x遞減)

    Convex(vector<Point> poly) : A(move(poly)), n(A.size()) {
        assert(n >= 3);
        // 確保以 (x, y) 最小點為起點
        auto min_it = min_element(A.begin(), A.end());
        rotate(A.begin(), min_it, A.end());

        // 沿 x 軸極值點切分成下凸包與上凸包
        auto max_it = max_element(A.begin(), A.end());
        lower.assign(A.begin(), max_it + 1);
        upper.assign(max_it, A.end());
        upper.push_back(A[0]);

        // 預先計算各邊方向向量 (用於極角二分搜)
        V.resize(n);
        for (int i = 0; i < n; i++) {
            V[i] = A[(i + 1) % n] - A[i];
        }
    }

    // 判斷點相對於直線的位置 (左側 > 0, 線上 == 0, 右側 < 0)
    int pt_side(Point p, Line L) const {
        return sgn((L.b - L.a) ^ (p - L.a));
    }

    // 單側凸鏈包含測試 (comp: less / greater)
    int inside_chain(Point p, const vector<Point> &chain, auto comp) const {
        auto it = lower_bound(chain.begin(), chain.end(), p, comp);
        if (it == chain.end()) return 0;
        if (it == chain.begin()) return p == *it ? 1 : 0;
        Point p1 = *prev(it), p2 = *it;
        int s = sgn((p2 - p1) ^ (p - p1));
        if (s == 0) return 1; // 落在邊界上
        return s > 0 ? 2 : 0; // 2: 嚴格內部, 0: 外部
    }

    // ==========================================================
    // 功能 1: 判斷點是否在凸包內 (O(log N))
    // 回傳值: 0: 外部, 1: 邊界上, 2: 嚴格內部
    // ==========================================================
    int inside(Point p) const {
        if (p.x < lower[0].x - EPS || p.x > lower.back().x + EPS) return 0;
        return min(inside_chain(p, lower, less<Point>{}),
                   inside_chain(p, upper, greater<Point>{}));
    }

    static bool cmp_cross(const Point &a, const Point &b) {
        return sgn(a ^ b) > 0;
    }

    // ==========================================================
    // 功能 2: 給定方向向量，找凸包上的極值頂點 (O(log N))
    // close = true: 取邊界起點，close = false: 取邊界終點
    // ==========================================================
    int tangent(Point v, bool close = true) const {
        assert(v != Point{});
        auto l = V.begin(), r = V.begin() + lower.size() - 1;
        if (v < Point{}) l = r, r = V.end();
        if (close) return (lower_bound(l, r, v, cmp_cross) - V.begin()) % n;
        return (upper_bound(l, r, v, cmp_cross) - V.begin()) % n;
    }

    // ==========================================================
    // 功能 3: 求凸包外部點 p 對凸包的兩條切線切點索引 (O(log N))
    // 若點在凸包內 (inside == 2)，回傳 {-1, -1}
    // ==========================================================
    array<int, 2> tangent2(Point p) const {
        if (inside(p) == 2) return {-1, -1};

        // 點若剛好落在凸包頂點上時的特判
        auto it_l = lower_bound(lower.begin(), lower.end(), p);
        if (it_l != lower.end() && p == *it_l) {
            int s = it_l - lower.begin();
            return {(s + 1) % n, (s - 1 + n) % n};
        }
        auto it_u = lower_bound(upper.begin(), upper.end(), p, greater<Point>{});
        if (it_u != upper.end() && p == *it_u) {
            int s = (it_u - upper.begin()) + (int)lower.size() - 1;
            return {(s + 1) % n, (s - 1 + n) % n};
        }

        // 不動點迭代 (Fixed-point Iteration)，通常 2~3 輪內快速收斂
        array<int, 2> t{-1, -1};
        for (int i = 0; i != t[0]; i = tangent(A[t[0] = i] - p, false));
        for (int i = 0; i != t[1]; i = tangent(p - A[t[1] = i], true));
        return t;
    }

    int find_edge(int l, int r, Line L) const {
        int target_s = pt_side(A[l % n], L);
        int low = l, high = r;
        while (low + 1 < high) {
            int mid = (low + high) / 2;
            if (pt_side(A[mid % n], L) == target_s) low = mid;
            else high = mid;
        }
        return low % n;
    }

    // ==========================================================
    // 功能 4: 求直線與凸包的相交邊索引 (O(log N))
    // 回傳相交邊起點索引: 每條邊為 A[i] -> A[(i+1)%n]
    // 若切於單一頂點回傳 {頂點索引}，不相交回傳空向量 {}
    // ==========================================================
    vector<int> intersect(Line L) const {
        int l = tangent(L.a - L.b);
        int r = tangent(L.b - L.a);
        if (pt_side(A[l], L) == 0) return {l};
        if (pt_side(A[r], L) == 0) return {r};
        // 兩側極端點在直線同側，代表直線未穿透凸包
        if (pt_side(A[l], L) * pt_side(A[r], L) > 0) return {};

        if (r < l) r += n;
        int e1 = find_edge(l, r, L);
        int e2 = find_edge(r, l + n, L);
        return {e1, e2};
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // 建立正方形凸包 (逆時針)
    vector<Point> poly = {{0, 0}, {4, 0}, {4, 4}, {0, 4}};
    Convex ch(poly);

    // 1. 點在凸包內
    cout << "Inside: " << ch.inside(Point(2, 2)) << "\n"; // 2 (內部)
    cout << "OnEdge: " << ch.inside(Point(0, 2)) << "\n"; // 1 (邊界)
    cout << "Outside: " << ch.inside(Point(5, 5)) << "\n"; // 0 (外部)

    // 2. 向量極值點 (往東北方向 (1, 1) 的最遠頂點)
    int ext = ch.tangent(Point(1, 1));
    cout << "Extreme Pt: (" << ch.A[ext].x << ", " << ch.A[ext].y << ")\n";

    // 3. 外部點求切線切點 (從點 (5, -1) 望向凸包)
    auto tangs = ch.tangent2(Point(5, -1));
    cout << "Tangents: " << tangs[0] << ", " << tangs[1] << "\n";

    // 4. 直線相交 (水平線 y = 2)
    Line line(Point(-1, 2), Point(5, 2));
    auto edges = ch.intersect(line);
    cout << "Intersects at edges: ";
    for (int e : edges) cout << e << " ";
    cout << "\n";

    return 0;
}