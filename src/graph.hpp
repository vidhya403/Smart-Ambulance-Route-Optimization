
#pragma once
#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <fstream>
#include <functional>
#include <iomanip>
#include <iostream>
#include <map>
#include <queue>
#include <random>
#include <set>
#include <sstream>
#include <string>
#include <unordered_set>
#include <vector>
using namespace std;

const double INF = 1e18;
const double TRAFFIC_MULT[3] = {1.0, 1.5, 2.5};               // LOW, MODERATE, HEAVY
const char* const TRAFFIC_NAME[3] = {"LOW", "MODERATE", "HEAVY"};
const char* const PRIO_NAME[3] = {"CRITICAL", "SERIOUS", "MINOR"};
enum Status { AVAILABLE, DISPATCHED, BUSY, RETURNING };
const char* const STATUS_NAME[4] = {"AVAILABLE", "DISPATCHED", "BUSY", "RETURNING"};

struct Node { string name; double x, y; };
struct Road { int u, v; double base; int traffic; bool blocked; };

struct Graph {
    vector<Node> nodes;
    vector<Road> roads;
    vector<vector<pair<int, int>>> adj;  // (neighbour, road id)

    int n() const { return (int)nodes.size(); }
    int m() const { return (int)roads.size(); }
    int addNode(const string& name, double x = 0, double y = 0) {
        nodes.push_back({name, x, y});
        adj.emplace_back();
        return n() - 1;
    }
    int addRoad(int u, int v, double base, int traffic = 0) {
        roads.push_back({u, v, base, traffic, false});
        int id = m() - 1;
        adj[u].push_back({v, id});
        adj[v].push_back({u, id});
        return id;
    }
    
    double w(int r) const {
        const Road& e = roads[r];
        return e.blocked ? INF : e.base * TRAFFIC_MULT[e.traffic];
    }
    // cheapest usable road between u and v (-1 if none)
    int findRoad(int u, int v) const {
        int best = -1;
        for (auto& p : adj[u])
            if (p.first == v && w(p.second) < INF && (best < 0 || w(p.second) < w(best))) best = p.second;
        return best;
    }
};

struct Hospital { int node; int beds; set<string> fac; };
struct Ambulance { string name; int node; int status; int dest; };
struct Emergency { int id; int node; int prio; string need; };  // prio 0 = CRITICAL

struct City {
    Graph g;
    vector<Hospital> hosp;
    vector<Ambulance> amb;
    vector<Emergency> pending;
};

inline string pretty(string s) { replace(s.begin(), s.end(), '_', ' '); return s; }
inline string upper(string s) { for (auto& ch : s) ch = (char)toupper((unsigned char)ch); return s; }
inline string fmt(double v, int p = 2) { char b[64]; snprintf(b, sizeof b, "%.*f", p, v); return b; }
inline string nodeName(const City& c, int n) { return pretty(c.g.nodes[n].name); }

inline bool loadCity(const string& file, City& c, string& err) {
    ifstream in(file);
    if (!in) { err = "cannot open " + file; return false; }
    string line;
    int ln = 0;
    auto fail = [&](const string& m) { err = "line " + to_string(ln) + ": " + m; return false; };
    while (getline(in, line)) {
        ln++;
        size_t h = line.find('#');
        if (h != string::npos) line.erase(h);
        istringstream ss(line);
        string kw;
        if (!(ss >> kw)) continue;
        kw = upper(kw);
        if (kw == "NODE") {
            int id; string nm; double x, y;
            if (!(ss >> id >> nm >> x >> y)) return fail("expected: NODE id name x y");
            if (id != c.g.n()) return fail("node ids must be 0,1,2,... in order");
            c.g.addNode(nm, x, y);
        } else if (kw == "ROAD") {
            int u, v; double m; string tr;
            if (!(ss >> u >> v >> m)) return fail("expected: ROAD u v minutes [traffic]");
            if (u < 0 || v < 0 || u >= c.g.n() || v >= c.g.n() || u == v || m <= 0) return fail("invalid road");
            int id = c.g.addRoad(u, v, m);
            if (ss >> tr) {
                tr = upper(tr);
                if (tr == "MODERATE") c.g.roads[id].traffic = 1;
                else if (tr == "HEAVY") c.g.roads[id].traffic = 2;
                else if (tr == "BLOCKED") c.g.roads[id].blocked = true;
                else if (tr != "LOW") return fail("traffic must be LOW, MODERATE, HEAVY or BLOCKED");
            }
        } else if (kw == "HOSPITAL") {
            int node, beds; string fl;
            if (!(ss >> node >> beds)) return fail("expected: HOSPITAL node beds facilities");
            if (node < 0 || node >= c.g.n()) return fail("invalid hospital node");
            Hospital hs{node, beds, {}};
            if (ss >> fl) {
                stringstream fs(upper(fl)); string f;
                while (getline(fs, f, ',')) if (!f.empty() && f != "NONE") hs.fac.insert(f);
            }
            c.hosp.push_back(hs);
        } else if (kw == "AMBULANCE") {
            string nm; int node;
            if (!(ss >> nm >> node) || node < 0 || node >= c.g.n()) return fail("expected: AMBULANCE name node");
            c.amb.push_back({nm, node, AVAILABLE, -1});
        } else if (kw == "EMERGENCY") {
            int node; string p, need = "NONE";
            if (!(ss >> node >> p) || node < 0 || node >= c.g.n()) return fail("expected: EMERGENCY node priority [need]");
            ss >> need; need = upper(need); p = upper(p);
            int pr = p == "CRITICAL" ? 0 : p == "SERIOUS" ? 1 : p == "MINOR" ? 2 : -1;
            if (pr < 0) return fail("priority must be CRITICAL, SERIOUS or MINOR");
            c.pending.push_back({(int)c.pending.size() + 1, node, pr, need});
        } else return fail("unknown keyword " + kw);
    }
    if (c.g.n() == 0) { err = "no nodes found"; return false; }
    return true;
}
