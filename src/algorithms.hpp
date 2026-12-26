#pragma once
#include "graph.hpp"

struct Result {
    bool found = false;
    double cost = INF;
    vector<int> path;
    long long explored = 0;     
    long long edgeChecks = 0;   
    double us = 0;             
};
using Clock = chrono::steady_clock;
inline double elapsedUs(Clock::time_point t0) { return chrono::duration<double, micro>(Clock::now() - t0).count(); }
typedef pair<double, int> PDI;
typedef priority_queue<PDI, vector<PDI>, greater<PDI>> MinHeap;

inline vector<int> buildPath(const vector<int>& par, int s, int t) {
    vector<int> p;
    for (int v = t; v != -1; v = par[v]) { p.push_back(v); if (v == s) break; }
    reverse(p.begin(), p.end());
    if (p.empty() || p[0] != s) p.clear();
    return p;
}


inline Result dijkstra(const Graph& g, int s, int t, const vector<char>* bn = nullptr, const vector<char>* br = nullptr,
                       vector<double>* dOut = nullptr, vector<int>* pOut = nullptr) {
    auto t0 = Clock::now();
    Result r;
    int n = g.n();
    vector<double> d(n, INF);
    vector<int> par(n, -1);
    vector<char> done(n, 0);
    MinHeap pq;
    d[s] = 0; pq.push({0, s});
    while (!pq.empty()) {
        auto [du, u] = pq.top(); pq.pop();
        if (done[u]) continue;
        done[u] = 1; r.explored++;
        if (u == t) break;
        for (auto [v, id] : g.adj[u]) {
            if ((br && (*br)[id]) || (bn && (*bn)[v])) continue;
            double w = g.w(id);
            if (w >= INF) continue;
            r.edgeChecks++;
            if (du + w < d[v]) { d[v] = du + w; par[v] = u; pq.push({d[v], v}); }
        }
    }
    if (t >= 0 && d[t] < INF) { r.found = true; r.cost = d[t]; r.path = buildPath(par, s, t); }
    if (dOut) *dOut = d;
    if (pOut) *pOut = par;
    r.us = elapsedUs(t0);
    return r;
}


inline Result bidirectional(const Graph& g, int s, int t) {
    auto t0 = Clock::now();
    Result r;
    int n = g.n();
    if (s == t) { r.found = true; r.cost = 0; r.path = {s}; r.explored = 1; r.us = elapsedUs(t0); return r; }
    vector<double> d[2] = {vector<double>(n, INF), vector<double>(n, INF)};
    vector<int> par[2] = {vector<int>(n, -1), vector<int>(n, -1)};
    vector<char> done[2] = {vector<char>(n, 0), vector<char>(n, 0)};
    MinHeap pq[2];
    d[0][s] = 0; d[1][t] = 0; pq[0].push({0, s}); pq[1].push({0, t});
    double mu = INF; int meet = -1;
    while (!pq[0].empty() && !pq[1].empty()) {
        if (pq[0].top().first + pq[1].top().first >= mu) break;     // stopping rule
        int side = pq[0].top().first <= pq[1].top().first ? 0 : 1;
        auto [du, u] = pq[side].top(); pq[side].pop();
        if (done[side][u]) continue;
        done[side][u] = 1; r.explored++;
        for (auto [v, id] : g.adj[u]) {
            double w = g.w(id);
            if (w >= INF) continue;
            r.edgeChecks++;
            if (du + w < d[side][v]) { d[side][v] = du + w; par[side][v] = u; pq[side].push({d[side][v], v}); }
            if (d[1 - side][v] < INF && d[side][v] + d[1 - side][v] < mu) { mu = d[side][v] + d[1 - side][v]; meet = v; }
        }
    }
    if (meet >= 0) {
        r.found = true; r.cost = mu;
        r.path = buildPath(par[0], s, meet);
        for (int v = par[1][meet]; v != -1; v = par[1][v]) r.path.push_back(v);
    }
    r.us = elapsedUs(t0);
    return r;
}


inline Result bellmanFord(const Graph& g, int s, int t) {
    auto t0 = Clock::now();
    Result r;
    int n = g.n();
    vector<double> d(n, INF);
    vector<int> par(n, -1);
    vector<char> touched(n, 0);
    d[s] = 0; touched[s] = 1;
    for (int pass = 0; pass < n - 1; pass++) {
        bool changed = false;
        for (int id = 0; id < g.m(); id++) {
            double w = g.w(id);
            if (w >= INF) continue;
            const Road& e = g.roads[id];
            for (int dir = 0; dir < 2; dir++) {
                int a = dir ? e.v : e.u, b = dir ? e.u : e.v;
                r.edgeChecks++;
                if (d[a] < INF && d[a] + w < d[b]) { d[b] = d[a] + w; par[b] = a; touched[b] = 1; changed = true; }
            }
        }
        if (!changed) break;
    }
    for (char c : touched) r.explored += c;
    if (d[t] < INF) { r.found = true; r.cost = d[t]; r.path = buildPath(par, s, t); }
    r.us = elapsedUs(t0);
    return r;
}


inline Result floydWarshall(const Graph& g, int s, int t) {
    auto t0 = Clock::now();
    Result r;
    int n = g.n();
    vector<double> d((size_t)n * n, INF);
    vector<int> nx((size_t)n * n, -1);
    for (int i = 0; i < n; i++) { d[(size_t)i * n + i] = 0; nx[(size_t)i * n + i] = i; }
    for (int id = 0; id < g.m(); id++) {
        double w = g.w(id);
        if (w >= INF) continue;
        int u = g.roads[id].u, v = g.roads[id].v;
        if (w < d[(size_t)u * n + v]) { d[(size_t)u * n + v] = d[(size_t)v * n + u] = w; nx[(size_t)u * n + v] = v; nx[(size_t)v * n + u] = u; }
    }
    for (int k = 0; k < n; k++)
        for (int i = 0; i < n; i++) {
            double dik = d[(size_t)i * n + k];
            if (dik >= INF) continue;
            for (int j = 0; j < n; j++)
                if (dik + d[(size_t)k * n + j] < d[(size_t)i * n + j]) {
                    d[(size_t)i * n + j] = dik + d[(size_t)k * n + j];
                    nx[(size_t)i * n + j] = nx[(size_t)i * n + k];
                }
        }
    r.explored = n;
    r.edgeChecks = (long long)n * n * n;
    if (d[(size_t)s * n + t] < INF) {
        r.found = true; r.cost = d[(size_t)s * n + t];
        for (int u = s; u != t; u = nx[(size_t)u * n + t]) r.path.push_back(u);
        r.path.push_back(t);
    }
    r.us = elapsedUs(t0);
    return r;
}

inline double pathCost(const Graph& g, const vector<int>& p) {
    double c = 0;
    for (size_t i = 0; i + 1 < p.size(); i++) {
        int id = g.findRoad(p[i], p[i + 1]);
        if (id < 0) return INF;
        c += g.w(id);
    }
    return c;
}

// 5. Yen's algorithm: K shortest loop-free paths (alternative routes). Uses Dijkstra as a subroutine.
inline vector<Result> yenKShortest(const Graph& g, int s, int t, int K) {
    vector<Result> A, B;
    Result first = dijkstra(g, s, t);
    if (!first.found) return A;
    A.push_back(first);
    while ((int)A.size() < K) {
        vector<int> prev = A.back().path;
        for (size_t i = 0; i + 1 < prev.size(); i++) {
            int spur = prev[i];
            vector<int> root(prev.begin(), prev.begin() + i + 1);
            vector<char> bn(g.n(), 0), br(g.m(), 0);
            for (auto& p : A)
                if (p.path.size() > i + 1 && equal(root.begin(), root.end(), p.path.begin()))
                    for (auto [v, id] : g.adj[spur]) if (v == p.path[i + 1]) br[id] = 1;
            for (size_t j = 0; j < i; j++) bn[root[j]] = 1;
            Result sp = dijkstra(g, spur, t, &bn, &br);
            if (!sp.found) continue;
            Result c;
            c.found = true; c.path = root;
            c.path.insert(c.path.end(), sp.path.begin() + 1, sp.path.end());
            c.cost = pathCost(g, c.path);
            bool dup = false;
            for (auto& b : B) if (b.path == c.path) dup = true;
            for (auto& a : A) if (a.path == c.path) dup = true;
            if (!dup) B.push_back(c);
        }
        if (B.empty()) break;
        auto it = min_element(B.begin(), B.end(), [](const Result& a, const Result& b) { return a.cost < b.cost; });
        A.push_back(*it);
        B.erase(it);
    }
    return A;
}

// 6. Tarjan's bridge-finding (DFS low-link): roads whose closure would split the city. O(V+E).
inline vector<int> findBridges(const Graph& g) {
    int n = g.n(), timer = 0;
    vector<int> tin(n, -1), low(n, 0), res;
    function<void(int, int)> dfs = [&](int u, int pe) {
        tin[u] = low[u] = timer++;
        for (auto [v, id] : g.adj[u]) {
            if (id == pe || g.w(id) >= INF) continue;
            if (tin[v] != -1) low[u] = min(low[u], tin[v]);
            else { dfs(v, id); low[u] = min(low[u], low[v]); if (low[v] > tin[u]) res.push_back(id); }
        }
    };
    for (int i = 0; i < n; i++) if (tin[i] == -1) dfs(i, -1);
    return res;
}

// 7. BFS reachability: how many junctions can be reached from s over usable roads
inline int reachableCount(const Graph& g, int s) {
    vector<char> seen(g.n(), 0);
    queue<int> q;
    q.push(s); seen[s] = 1;
    int cnt = 0;
    while (!q.empty()) {
        int u = q.front(); q.pop(); cnt++;
        for (auto [v, id] : g.adj[u]) if (!seen[v] && g.w(id) < INF) { seen[v] = 1; q.push(v); }
    }
    return cnt;
}

// ---------- benchmark on random connected graphs of increasing size ----------
struct BenchRow { int V = 0, E = 0; double dij = 0, bi = 0, bf = 0, fw = -1, expD = 0, expB = 0; bool ok = true; };

inline Graph randomGraph(int n, mt19937& rng) {
    Graph g;
    for (int i = 0; i < n; i++) g.addNode("N" + to_string(i));
    uniform_int_distribution<int> W(1, 20);
    unordered_set<long long> used;
    auto key = [&](int a, int b) { if (a > b) swap(a, b); return (long long)a * n + b; };
    for (int i = 1; i < n; i++) { int j = (int)(rng() % i); g.addRoad(i, j, W(rng)); used.insert(key(i, j)); }
    int extra = 2 * n, tries = 0;
    while (extra > 0 && tries < 20 * n) {
        tries++;
        int a = (int)(rng() % n), b = (int)(rng() % n);
        if (a == b || used.count(key(a, b))) continue;
        used.insert(key(a, b)); g.addRoad(a, b, W(rng)); extra--;
    }
    return g;
}

inline vector<BenchRow> runBenchmark(const vector<int>& sizes, int Q = 10, int fwLimit = 400) {
    mt19937 rng(2024);
    vector<BenchRow> rows;
    for (int n : sizes) {
        Graph g = randomGraph(n, rng);
        BenchRow r; r.V = n; r.E = g.m();
        double sd = 0, sb = 0, sf = 0; long long ed = 0, eb = 0;
        for (int i = 0; i < Q; i++) {
            int s = (int)(rng() % n), t = (int)(rng() % n);
            if (s == t) t = (t + 1) % n;
            Result a = dijkstra(g, s, t), b = bidirectional(g, s, t), c = bellmanFord(g, s, t);
            sd += a.us; sb += b.us; sf += c.us; ed += a.explored; eb += b.explored;
            if (fabs(a.cost - b.cost) > 1e-6 || fabs(a.cost - c.cost) > 1e-6) r.ok = false;
            if (i == 0 && n <= fwLimit) {
                Result d = floydWarshall(g, s, t);
                r.fw = d.us;
                if (fabs(a.cost - d.cost) > 1e-6) r.ok = false;
            }
        }
        r.dij = sd / Q; r.bi = sb / Q; r.bf = sf / Q;
        r.expD = (double)ed / Q; r.expB = (double)eb / Q;
        rows.push_back(r);
    }
    return rows;
}
