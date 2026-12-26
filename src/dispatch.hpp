
#pragma once
#include "algorithms.hpp"

struct AmbOption { string name; int node; double eta; };
struct HospOption { int idx, node; double eta; int beds; string fac; bool eligible; string reason; };

struct Trip {
    int no = 0;
    Emergency em{};
    bool ok = false;
    string message;
    int ambIdx = -1, hospIdx = -1;
    string ambName, hospName, trace;
    vector<AmbOption> ambOpts;
    vector<HospOption> hospOpts;
    Result toScene, toHosp, reroute;
    vector<Result> alts;                       
    int blockedRoad = -1;                     
    vector<pair<string, Result>> algos;       
    double total() const { return toScene.cost + toHosp.cost; }
};

inline string facStr(const set<string>& f) {
    if (f.empty()) return "NONE";
    string s;
    for (auto& x : f) { if (!s.empty()) s += ","; s += x; }
    return s;
}

inline Trip dispatchEmergency(City& c, const Emergency& em, int tripNo) {
    Trip t; t.no = tripNo; t.em = em;
    Graph& g = c.g;
    vector<double> d; vector<int> par;
    dijkstra(g, em.node, -1, nullptr, nullptr, &d, &par);   

    
    int bestA = -1;
    for (size_t i = 0; i < c.amb.size(); i++) {
        auto& a = c.amb[i];
        if (a.status != AVAILABLE || d[a.node] >= INF) continue;
        t.ambOpts.push_back({a.name, a.node, d[a.node]});
        if (bestA < 0 || d[a.node] < d[c.amb[bestA].node]) bestA = (int)i;
    }
    sort(t.ambOpts.begin(), t.ambOpts.end(), [](const AmbOption& a, const AmbOption& b) { return a.eta < b.eta; });
    if (bestA < 0) { t.message = "No available ambulance can reach the scene."; return t; }

    
    int bestH = -1;
    for (size_t i = 0; i < c.hosp.size(); i++) {
        auto& h = c.hosp[i];
        HospOption o{(int)i, h.node, d[h.node], h.beds, facStr(h.fac), true, "eligible"};
        if (d[h.node] >= INF) { o.eligible = false; o.reason = "unreachable"; }
        else if (h.beds <= 0) { o.eligible = false; o.reason = "no free beds"; }
        else if (em.need != "NONE" && !h.fac.count(em.need)) { o.eligible = false; o.reason = "no " + em.need; }
        if (o.eligible && (bestH < 0 || o.eta < d[c.hosp[bestH].node])) bestH = (int)i;
        t.hospOpts.push_back(o);
    }
    sort(t.hospOpts.begin(), t.hospOpts.end(), [](const HospOption& a, const HospOption& b) { return a.eta < b.eta; });
    if (bestH < 0) { t.message = "No eligible hospital (beds / facility / reachability)."; return t; }

    int ambNode = c.amb[bestA].node, hospNode = c.hosp[bestH].node;
    t.ambIdx = bestA; t.hospIdx = bestH;
    t.ambName = c.amb[bestA].name; t.hospName = nodeName(c, hospNode);

    
    t.toScene = dijkstra(g, ambNode, em.node);
    t.toHosp = dijkstra(g, em.node, hospNode);

    
    t.algos.push_back({"Dijkstra (heap)", t.toScene});
    t.algos.push_back({"Bidirectional Dijkstra", bidirectional(g, ambNode, em.node)});
    t.algos.push_back({"Bellman-Ford", bellmanFord(g, ambNode, em.node)});
    t.algos.push_back({"Floyd-Warshall", floydWarshall(g, ambNode, em.node)});

    
    t.alts = yenKShortest(g, ambNode, em.node, 3);

    
    if (t.toScene.path.size() >= 2) {
        int worst = -1;
        for (size_t i = 0; i + 1 < t.toScene.path.size(); i++) {
            int id = g.findRoad(t.toScene.path[i], t.toScene.path[i + 1]);
            if (id >= 0 && (worst < 0 || g.w(id) > g.w(worst))) worst = id;
        }
        if (worst >= 0) {
            g.roads[worst].blocked = true;
            t.reroute = dijkstra(g, ambNode, em.node);
            g.roads[worst].blocked = false;
            t.blockedRoad = worst;
        }
    }


    c.amb[bestA].status = BUSY;
    c.amb[bestA].dest = hospNode;
    c.hosp[bestH].beds--;
    t.trace = "AVAILABLE > DISPATCHED > BUSY";
    t.ok = true;
    return t;
}


inline void completeTrips(City& c) {
    for (auto& a : c.amb)
        if (a.status == BUSY) {
            a.status = RETURNING;
            cout << "  " << a.name << ": BUSY -> RETURNING";
            a.node = a.dest; a.status = AVAILABLE;
            cout << " -> AVAILABLE at " << nodeName(c, a.node) << "\n";
        }
}
