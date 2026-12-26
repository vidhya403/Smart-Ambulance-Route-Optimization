// Smart Ambulance Route Optimization - Design and Analysis of Algorithms project (C++17, no external libraries)
//   ./ambulance [city_file] [--demo]
#include "dashboard.hpp"

struct Session {
    City city, snap;
    vector<Trip> trips;
    vector<BenchRow> bench;
    int tripCounter = 0, emergencyCounter = 0;
};

static bool readLine(const string& p, string& out) { cout << p; cout.flush(); return (bool)getline(cin, out); }
static int readInt(const string& p, int lo, int hi) {
    string s;
    while (true) {
        if (!readLine(p, s)) return lo;
        try { int v = stoi(s); if (v >= lo && v <= hi) return v; } catch (...) {}
        cout << "  Please enter a number from " << lo << " to " << hi << ".\n";
    }
}

static void printCity(const City& c) {
    const Graph& g = c.g;
    cout << "\nJunctions:\n";
    for (int i = 0; i < g.n(); i++) cout << "  " << setw(2) << i << "  " << pretty(g.nodes[i].name) << "\n";
    cout << "\nRoads (id: from - to | base min | traffic | effective min):\n";
    for (int id = 0; id < g.m(); id++) {
        const Road& e = g.roads[id];
        cout << "  " << setw(2) << id << ": " << left << setw(16) << nodeName(c, e.u) << " - " << setw(16) << nodeName(c, e.v) << right
             << " | " << setw(5) << e.base << " | " << left << setw(9) << (e.blocked ? "BLOCKED" : TRAFFIC_NAME[e.traffic]) << right << " | "
             << (e.blocked ? string("--") : fmt(g.w(id), 2)) << "\n";
    }
    cout << "\nHospitals:\n";
    for (auto& h : c.hosp) cout << "  " << left << setw(18) << nodeName(c, h.node) << right << " beds " << h.beds << "  facilities " << facStr(h.fac) << "\n";
    cout << "Ambulances:\n";
    for (auto& a : c.amb) cout << "  " << a.name << " at " << nodeName(c, a.node) << " [" << STATUS_NAME[a.status] << "]\n";
}

static void printPath(const City& c, const vector<int>& p) {
    for (size_t i = 0; i < p.size(); i++) cout << (i ? " -> " : "") << nodeName(c, p[i]);
}

static void printAlgoTable(const vector<pair<string, Result>>& rows) {
    cout << left << setw(24) << "  Algorithm" << right << setw(9) << "Cost" << setw(10) << "Explored" << setw(13) << "EdgeChecks" << setw(13) << "Time" << "  Complexity\n";
    for (auto& a : rows)
        cout << "  " << left << setw(22) << a.first << right << setw(9) << fmt(a.second.cost, 2) << setw(10) << a.second.explored << setw(13) << a.second.edgeChecks
             << setw(13) << tmStr(a.second.us, false) << "  " << complexity(a.first) << "\n";
}

static void printTrip(const City& c, const Trip& t) {
    cout << "\n=== Emergency #" << t.no << " | " << PRIO_NAME[t.em.prio] << " | accident at " << nodeName(c, t.em.node) << " | needs " << t.em.need << " ===\n";
    if (!t.ok) { cout << "  FAILED: " << t.message << "\n"; return; }
    cout << "Ambulance selection (multi-source Dijkstra):\n";
    for (auto& o : t.ambOpts) cout << "  " << left << setw(7) << o.name << setw(16) << nodeName(c, o.node) << right << "ETA " << setw(6) << fmt(o.eta) << " min" << (o.name == t.ambName ? "   <-- selected" : "") << "\n";
    cout << "Hospital selection (fastest ELIGIBLE, not just closest):\n";
    for (size_t i = 0; i < t.hospOpts.size(); i++) {
        auto& o = t.hospOpts[i];
        bool chosen = o.idx == t.hospIdx;
        cout << "  " << left << setw(18) << nodeName(c, o.node) << right << "ETA " << setw(6) << (o.eta >= INF ? string("--") : fmt(o.eta)) << " min  beds " << setw(2) << o.beds << "  " << left << setw(20) << o.fac << right
             << (chosen ? "<-- SELECTED" : o.eligible ? "eligible" : "rejected: " + o.reason) << (i == 0 ? "  (closest)" : "") << "\n";
    }
    cout << "Ambulance route (" << fmt(t.toScene.cost) << " min): "; printPath(c, t.toScene.path);
    cout << "\nHospital route  (" << fmt(t.toHosp.cost) << " min): "; printPath(c, t.toHosp.path);
    cout << "\nTotal time (ambulance -> scene -> hospital): " << fmt(t.total()) << " minutes\n";
    for (size_t k = 1; k < t.alts.size(); k++) { cout << "Alternative route " << k + 1 << " (" << fmt(t.alts[k].cost) << " min): "; printPath(c, t.alts[k].path); cout << "\n"; }
    if (t.blockedRoad >= 0) {
        const Road& e = c.g.roads[t.blockedRoad];
        cout << "Dynamic rerouting: block " << nodeName(c, e.u) << " - " << nodeName(c, e.v) << " -> ";
        if (t.reroute.found) { cout << "new route " << fmt(t.reroute.cost) << " min (+" << fmt(t.reroute.cost - t.toScene.cost) << "): "; printPath(c, t.reroute.path); cout << "\n"; }
        else cout << "scene unreachable\n";
    }
    cout << "Algorithm comparison (ambulance -> scene):\n";
    printAlgoTable(t.algos);
}

static void printBench(const vector<BenchRow>& rows) {
    cout << "\n" << right << setw(6) << "V" << setw(7) << "E" << setw(13) << "Dijkstra" << setw(13) << "Bidirect." << setw(13) << "BellmanFord" << setw(13) << "FloydWarsh." << setw(14) << "Explored D/B" << "  match\n";
    for (auto& r : rows)
        cout << setw(6) << r.V << setw(7) << r.E << setw(13) << tmStr(r.dij, false) << setw(13) << tmStr(r.bi, false) << setw(13) << tmStr(r.bf, false)
             << setw(13) << (r.fw < 0 ? string("skipped") : tmStr(r.fw, false)) << setw(8) << fmt(r.expD, 0) << "/" << left << setw(5) << fmt(r.expB, 0) << right << "  " << (r.ok ? "yes" : "NO") << "\n";
}

static struct EmCmp {
    bool operator()(const Emergency& a, const Emergency& b) const { return a.prio != b.prio ? a.prio > b.prio : a.id > b.id; }
} emCmp;

static void processQueue(Session& s) {
    if (s.city.pending.empty()) { cout << "No pending emergencies. Add one first (menu 3).\n"; return; }
    if (s.trips.empty()) s.snap = s.city;
    priority_queue<Emergency, vector<Emergency>, EmCmp> pq(emCmp, s.city.pending);   // heap: critical first, then first-come-first-served
    s.city.pending.clear();
    cout << "\nProcessing " << pq.size() << " emergencies by priority (heap)...\n";
    while (!pq.empty()) {
        Emergency e = pq.top(); pq.pop();
        s.trips.push_back(dispatchEmergency(s.city, e, ++s.tripCounter));
        printTrip(s.city, s.trips.back());
    }
}

static void writeAll(Session& s) {
    vector<int> br = findBridges(s.city.g);
    const City& snap = s.trips.empty() ? s.city : s.snap;
    bool a = writeFile("dashboard.html", buildDashboard(snap, s.city, s.trips, s.bench, br, 0));
    bool a2 = writeFile("analysis.html", buildDashboard(snap, s.city, s.trips, s.bench, br, 1));
    bool a3 = writeFile("history.html", buildDashboard(snap, s.city, s.trips, s.bench, br, 2));
    bool b = writeFile("report.md", buildReport(s.city, s.trips, s.bench, br));
    bool c = writeFile("route_history.csv", historyCsv(s.city, s.trips));
    bool d = writeFile("performance.csv", benchCsv(s.bench));
    cout << (a && a2 && a3 && b && c && d ? "Written: dashboard.html, analysis.html, history.html, report.md, route_history.csv, performance.csv\n" : "Could not write some files (check folder permissions).\n");
    if (s.bench.empty()) cout << "Tip: run the benchmark (menu 7) first to include the performance chart.\n";
}

static void showRecalc(Session& s) {   // recompute the last trip with the current traffic / blocked roads
    for (int i = (int)s.trips.size() - 1; i >= 0; i--) {
        Trip& t = s.trips[i];
        if (!t.ok) continue;
        Graph& g = s.city.g;
        int from = s.snap.amb[t.ambIdx].node, hn = s.snap.hosp[t.hospIdx].node;
        Result a = dijkstra(g, from, t.em.node), b = dijkstra(g, t.em.node, hn);
        cout << "Recalculated trip #" << t.no << ": ";
        if (!a.found || !b.found) { cout << "destination unreachable now!\n"; return; }
        cout << fmt(a.cost) << " + " << fmt(b.cost) << " = " << fmt(a.cost + b.cost) << " min (was " << fmt(t.total()) << ")\n  New ambulance route: ";
        printPath(s.city, a.path); cout << "\n";
        return;
    }
}

static void menu(Session& s) {
    while (true) {
        cout << "\n===== SMART AMBULANCE ROUTE OPTIMIZATION =====\n"
             << " 1 Show city, roads, hospitals, ambulances\n 2 Dispatch pending emergencies (by priority)\n 3 Add a new emergency\n"
             << " 4 Set road traffic (low / moderate / heavy)\n 5 Block or unblock a road\n 6 Compare algorithms on any two junctions\n"
             << " 7 Run performance benchmark (random graphs)\n 8 Show critical roads (bridges)\n 9 Ambulance status and route history\n"
             << "10 Write dashboard.html + report.md + CSV files\n11 Complete trips (ambulances return to AVAILABLE)\n 0 Exit\n";
        int ch = readInt("Choose: ", 0, 11);
        City& c = s.city;
        if (ch == 0) break;
        if (ch == 1) printCity(c);
        else if (ch == 2) processQueue(s);
        else if (ch == 3) {
            int node = readInt("Accident junction id (0-" + to_string(c.g.n() - 1) + "): ", 0, c.g.n() - 1);
            int p = readInt("Priority 1=CRITICAL 2=SERIOUS 3=MINOR: ", 1, 3) - 1;
            int nd = readInt("Needs 0=none 1=ICU 2=TRAUMA 3=CARDIAC: ", 0, 3);
            const char* NEED[4] = {"NONE", "ICU", "TRAUMA", "CARDIAC"};
            c.pending.push_back({100 + ++s.emergencyCounter, node, p, NEED[nd]});
            cout << "Emergency added at " << nodeName(c, node) << " (" << PRIO_NAME[p] << ").\n";
        } else if (ch == 4 || ch == 5) {
            int id = readInt("Road id (0-" + to_string(c.g.m() - 1) + "; menu 1 lists them): ", 0, c.g.m() - 1);
            Road& e = c.g.roads[id];
            if (ch == 4) { e.traffic = readInt("Traffic 0=LOW 1=MODERATE 2=HEAVY: ", 0, 2); cout << "Road set to " << TRAFFIC_NAME[e.traffic] << ".\n"; }
            else { e.blocked = !e.blocked; cout << "Road " << nodeName(c, e.u) << " - " << nodeName(c, e.v) << (e.blocked ? " is now BLOCKED.\n" : " is open again.\n"); }
            cout << "Reachable junctions from " << nodeName(c, 0) << ": " << reachableCount(c.g, 0) << " of " << c.g.n() << "\n";
            showRecalc(s);
        } else if (ch == 6) {
            int a = readInt("From junction id: ", 0, c.g.n() - 1), b = readInt("To junction id: ", 0, c.g.n() - 1);
            vector<pair<string, Result>> rows = {{"Dijkstra (heap)", dijkstra(c.g, a, b)}, {"Bidirectional Dijkstra", bidirectional(c.g, a, b)},
                                                  {"Bellman-Ford", bellmanFord(c.g, a, b)}, {"Floyd-Warshall", floydWarshall(c.g, a, b)}};
            if (!rows[0].second.found) { cout << "No route exists.\n"; continue; }
            printAlgoTable(rows);
            auto alts = yenKShortest(c.g, a, b, 3);
            for (size_t k = 0; k < alts.size(); k++) { cout << "Route " << k + 1 << " (" << fmt(alts[k].cost) << " min): "; printPath(c, alts[k].path); cout << "\n"; }
        } else if (ch == 7) { s.bench = runBenchmark({50, 100, 200, 400, 800}); printBench(s.bench); }
        else if (ch == 8) {
            auto br = findBridges(c.g);
            cout << "Critical roads (closing any of these disconnects the city): " << (br.empty() ? "none" : "") << "\n";
            for (int id : br) cout << "  road " << id << ": " << nodeName(c, c.g.roads[id].u) << " - " << nodeName(c, c.g.roads[id].v) << "\n";
        } else if (ch == 9) {
            for (auto& a : c.amb) cout << "  " << a.name << " at " << nodeName(c, a.node) << " [" << STATUS_NAME[a.status] << "]\n";
            if (s.trips.empty()) cout << "No trips yet.\n";
            for (auto& t : s.trips) {
                cout << "  Trip " << t.no << ": " << PRIO_NAME[t.em.prio] << " at " << nodeName(c, t.em.node) << " -> ";
                if (t.ok) cout << t.ambName << ", " << t.hospName << ", total " << fmt(t.total()) << " min [" << t.trace << "]\n"; else cout << t.message << "\n";
            }
        } else if (ch == 10) writeAll(s);
        else if (ch == 11) { cout << "Completing trips:\n"; completeTrips(c); }
    }
}

static void demo(Session& s) {
    cout << "\n--- DEMO MODE ---";
    printCity(s.city);
    processQueue(s);
    auto br = findBridges(s.city.g);
    cout << "\nCritical roads (Tarjan bridges):\n";
    for (int id : br) cout << "  " << nodeName(s.city, s.city.g.roads[id].u) << " - " << nodeName(s.city, s.city.g.roads[id].v) << "\n";
    cout << "\nPerformance benchmark (random graphs, average of 10 queries):";
    s.bench = runBenchmark({50, 100, 200, 400, 800});
    printBench(s.bench);
    cout << "\nCompleting trips:\n";
    completeTrips(s.city);
    cout << "\n";
    writeAll(s);
    cout << "\nNOTE: educational simulation using input-file travel times. It does not use live GPS, traffic or hospital data.\n";
}

int main(int argc, char** argv) {
    cout << fixed << setprecision(2);
    string file = "sample_input.txt";
    bool isDemo = false;
    for (int i = 1; i < argc; i++) { string a = argv[i]; if (a == "--demo") isDemo = true; else file = a; }
    Session s;
    string err;
    if (!loadCity(file, s.city, err)) { cerr << "Error loading city: " << err << "\n"; return 1; }
    s.emergencyCounter = 0;
    cout << "Loaded " << file << ": " << s.city.g.n() << " junctions, " << s.city.g.m() << " roads, " << s.city.hosp.size() << " hospitals, "
         << s.city.amb.size() << " ambulances, " << s.city.pending.size() << " pending emergencies.\n";
    if (isDemo) demo(s); else menu(s);
    return 0;
}
