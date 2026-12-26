
#pragma once
#include "dispatch.hpp"

inline string tmStr(double us, bool html = true) {
    string u = html ? "µs" : "us";
    if (us < 1000) return fmt(us, 1) + " " + u;
    if (us < 1e6) return fmt(us / 1000, 2) + " ms";
    return fmt(us / 1e6, 2) + " s";
}
inline string complexity(const string& n) {
    if (n.rfind("Dijkstra", 0) == 0) return "O((V+E) log V)";
    if (n.rfind("Bidirectional", 0) == 0) return "O((V+E) log V), ~half the nodes";
    if (n == "Bellman-Ford") return "O(V·E)";
    return "O(V³)";
}
inline string chips(const Graph& g, const vector<int>& p, const char* cls) {
    string s;
    for (size_t i = 0; i < p.size(); i++) {
        if (i) s += "<span class=mut>›</span>";
        s += string("<span class='pill ") + cls + "'>" + pretty(g.nodes[p[i]].name) + "</span>";
    }
    return s;
}
inline string ptsStr(const Graph& g, const vector<int>& p) {
    string s;
    for (int v : p) s += fmt(g.nodes[v].x, 0) + "," + fmt(g.nodes[v].y, 0) + " ";
    return s;
}
inline string motionPath(const Graph& g, const vector<int>& a, const vector<int>& b) {
    string s; bool first = true;
    auto add = [&](int v) { s += string(first ? "M" : "L") + fmt(g.nodes[v].x, 0) + "," + fmt(g.nodes[v].y, 0) + " "; first = false; };
    for (int v : a) add(v);
    for (size_t i = 1; i < b.size(); i++) add(b[i]);
    return s;
}

inline string perfChart(const vector<BenchRow>& b) {
    if (b.empty()) return "<p class=mut>Run the benchmark (menu option 7, or --demo) to draw this chart.</p>";
    const double W = 640, H = 330, L = 66, R = 16, T = 16, B = 56;
    struct S { string n, col; vector<double> v; };
    vector<S> ser = {{"Dijkstra (heap)", "#60a5fa", {}}, {"Bidirectional Dijkstra", "#4ade80", {}},
                     {"Bellman-Ford", "#fbbf24", {}}, {"Floyd-Warshall", "#f472b6", {}}};
    double lo = 1e18, hi = 0;
    for (auto& r : b) {
        double v[4] = {r.dij, r.bi, r.bf, r.fw};
        for (int i = 0; i < 4; i++) { ser[i].v.push_back(v[i]); if (v[i] > 0) { lo = min(lo, max(v[i], 0.1)); hi = max(hi, v[i]); } }
    }
    double e0 = floor(log10(lo)), e1 = ceil(log10(max(hi, lo * 1.01)));
    if (e1 <= e0) e1 = e0 + 1;
    auto X = [&](size_t i) { return b.size() == 1 ? L + (W - L - R) / 2 : L + (W - L - R) * (double)i / (double)(b.size() - 1); };
    auto Y = [&](double v) { return T + (H - T - B) * (1 - (log10(max(v, 0.1)) - e0) / (e1 - e0)); };
    ostringstream s;
    s << "<svg viewBox='0 0 640 330' width='100%' role='img' aria-label='Execution time versus graph size'>";
    for (int e = (int)e0; e <= (int)e1; e++) {
        double y = Y(pow(10, e));
        s << "<line x1='" << L << "' x2='" << W - R << "' y1='" << fmt(y, 1) << "' y2='" << fmt(y, 1) << "' stroke='#1f2b45'/>"
          << "<text x='" << L - 8 << "' y='" << fmt(y + 4, 1) << "' text-anchor='end' fill='#8a99b8' font-size='11'>" << tmStr(pow(10, e)) << "</text>";
    }
    for (size_t i = 0; i < b.size(); i++)
        s << "<text x='" << fmt(X(i), 1) << "' y='" << H - B + 18 << "' text-anchor='middle' fill='#8a99b8' font-size='11'>" << b[i].V << "</text>";
    s << "<text x='" << (L + W - R) / 2 << "' y='" << H - B + 36 << "' text-anchor='middle' fill='#c7d2e8' font-size='12'>Number of junctions (V), E ≈ 3V · log scale</text>";
    for (size_t k = 0; k < ser.size(); k++) {
        string pts, dots;
        for (size_t i = 0; i < b.size(); i++)
            if (ser[k].v[i] > 0) {
                pts += fmt(X(i), 1) + "," + fmt(Y(ser[k].v[i]), 1) + " ";
                dots += "<circle cx='" + fmt(X(i), 1) + "' cy='" + fmt(Y(ser[k].v[i]), 1) + "' r='3.5' fill='" + ser[k].col + "'><title>" + ser[k].n + ", V=" + to_string(b[i].V) + ": " + tmStr(ser[k].v[i]) + "</title></circle>";
            }
        s << "<polyline points='" << pts << "' fill='none' stroke='" << ser[k].col << "' stroke-width='2.5'/>" << dots;
        s << "<rect x='" << L + k * 140 - (k >= 2 ? 0 : 0) << "' y='" << H - 14 << "' width='10' height='10' rx='2' fill='" << ser[k].col << "'/>"
          << "<text x='" << L + k * 140 + 15 << "' y='" << H - 5 << "' fill='#c7d2e8' font-size='10.5'>" << ser[k].n << "</text>";
    }
    s << "</svg>";
    return s.str();
}

static const char* CSS1 = R"CSS(
*{box-sizing:border-box}
body{margin:0;background:#0a1020;color:#e5ecf8;font:14px/1.5 'Segoe UI',system-ui,-apple-system,Arial,sans-serif}
header{display:flex;align-items:center;gap:14px;padding:12px 22px;background:#0d1530;border-bottom:1px solid #1f2b45;flex-wrap:wrap}
.logo{width:40px;height:40px;border-radius:10px;background:#ef4444;display:grid;place-items:center;font-weight:800;font-size:24px;color:#fff}
header h1{font-size:18px;margin:0}header small{color:#8a99b8;display:block}
.chip{padding:4px 12px;border-radius:999px;font-size:12px;font-weight:600;background:#12301f;color:#4ade80;border:1px solid #1f6b3a}
.chip.b{background:#102a4a;color:#60a5fa;border-color:#1e4f8f}
.sp{flex:1}
input[type=radio]{position:absolute;opacity:0;pointer-events:none}
.tabs{display:flex;gap:8px;padding:14px 22px 0;flex-wrap:wrap}
.tabs label{padding:8px 14px;border-radius:10px;background:#111a2e;border:1px solid #1f2b45;cursor:pointer;color:#8a99b8;font-weight:600}
.tabs label:hover{color:#fff}
input:focus-visible~.tabs label{outline:2px solid #60a5fa}
main{display:grid;grid-template-columns:minmax(0,1.45fr) minmax(0,1fr);gap:0 18px;padding:0 22px}
.wide{display:grid;grid-template-columns:minmax(0,1fr) minmax(0,1fr);gap:0 18px;padding:0 22px 26px}
@media(max-width:1000px){main,.wide{grid-template-columns:1fr}}
.card{background:#111a2e;border:1px solid #1f2b45;border-radius:14px;padding:14px 16px;margin-top:16px}
.card h2{margin:0 0 10px;font-size:14px;color:#9fb0d0;font-weight:600}
.stats{display:grid;grid-template-columns:repeat(4,1fr);gap:10px}
.stat{background:#0d1530;border:1px solid #1f2b45;border-radius:12px;padding:10px;text-align:center}
.stat b{display:block;font-size:26px;line-height:1.2}.stat span{color:#8a99b8;font-size:12px}
table{width:100%;border-collapse:collapse;font-size:12.5px}
th,td{padding:6px 8px;text-align:left;border-bottom:1px solid #1b2742}
th{color:#8a99b8;font-weight:600}
.num{text-align:right;font-variant-numeric:tabular-nums}
.ok{color:#4ade80}.no{color:#f87171}.mut{color:#8a99b8}
.pill{display:inline-block;padding:1px 9px;margin:2px 3px 2px 0;border-radius:6px;font-size:12px;font-weight:600}
.g{background:#12301f;color:#4ade80}.c{background:#0e3440;color:#22d3ee}.r{background:#3b1519;color:#f87171}.a{background:#3a2a0b;color:#fbbf24}.p{background:#2a2250;color:#c4b5fd}
.dot{display:inline-block;width:11px;height:11px;border-radius:50%;margin-right:6px;vertical-align:middle}
.trip{display:none}
svg text{font-family:inherit}
.wl{font-size:10px;fill:#9fb0d0;paint-order:stroke;stroke:#0a1020;stroke-width:3px}
.nl{font-size:11.5px;fill:#e5ecf8;text-anchor:middle;paint-order:stroke;stroke:#0a1020;stroke-width:3px}
.road:hover line:first-child{stroke-width:7}
.legend span{display:inline-block;margin:2px 16px 2px 0;font-size:12.5px;color:#c7d2e8;white-space:nowrap}
.legend i{display:inline-block;width:22px;height:0;border-top:4px solid;vertical-align:middle;margin-right:6px}
.sel{background:#102a1c}
.big b{font-size:28px}
.nav{display:flex;gap:6px;margin-left:12px;flex-wrap:wrap}
.nav a{padding:7px 14px;border-radius:9px;background:#111a2e;border:1px solid #1f2b45;color:#9fb0d0;font-weight:600;text-decoration:none}
.nav a:hover{color:#fff}.nav a.on{background:#1d4ed8;color:#fff;border-color:#3b82f6}
)CSS";


inline string buildDashboard(const City& snap, const City& live, const vector<Trip>& trips,
                             const vector<BenchRow>& bench, const vector<int>& bridges, int page = 0) {
    const Graph& g = live.g;
    ostringstream h;
    h << "<!DOCTYPE html><html lang='en'><head><meta charset='utf-8'><meta name='viewport' content='width=device-width,initial-scale=1'>"
      << "<title>Smart Ambulance Route Optimization</title><style>" << CSS1;
    for (size_t k = 0; k < trips.size(); k++)
        h << "#t" << k << ":checked~.pg .t" << k << "{display:block}#t" << k << ":checked~.tabs label[for=t" << k << "]{background:#1d4ed8;color:#fff;border-color:#3b82f6}";
    h << "</style></head><body>";
    if (page < 2)
        for (size_t k = 0; k < trips.size(); k++) h << "<input type='radio' name='t' id='t" << k << "'" << (k == 0 ? " checked" : "") << ">";
    const char* PAGE_FILE[3] = {"dashboard.html", "analysis.html", "history.html"};
    const char* PAGE_NAME[3] = {"Map &amp; Dispatch", "Algorithm Analysis", "Status &amp; History"};
    h << "<header><div class=logo>+</div><div><h1>Smart Ambulance Route Optimization</h1><small>Design and Analysis of Algorithms · C++17 engine</small></div>"
      << "<nav class=nav>";
    for (int p = 0; p < 3; p++) h << "<a href='" << PAGE_FILE[p] << "'" << (p == page ? " class=on" : "") << ">" << PAGE_NAME[p] << "</a>";
    h << "</nav><div class=sp></div><span class='chip'>SIMULATION ACTIVE</span></header>";
    if (page < 2) {
        h << "<div class=tabs>";
        for (size_t k = 0; k < trips.size(); k++)
            h << "<label for='t" << k << "'>Emergency #" << trips[k].no << " · " << PRIO_NAME[trips[k].em.prio] << " · " << nodeName(live, trips[k].em.node) << "</label>";
        if (trips.empty()) h << "<span class=mut>No emergencies dispatched yet. Use menu option 2 in the program, then regenerate.</span>";
        h << "</div>";
    }
    h << "<div class=pg>";

    
    if (page == 2) {
        h << "<div class=wide style='padding-top:6px'><div><div class=card><h2>Ambulance status (after dispatch)</h2><table><tr><th>Ambulance</th><th>Location</th><th>Status</th></tr>";
        for (auto& a : live.amb)
            h << "<tr><td><b>" << a.name << "</b></td><td>" << nodeName(live, a.node) << "</td><td class='" << (a.status == AVAILABLE ? "ok" : "no") << "'>" << STATUS_NAME[a.status] << "</td></tr>";
        h << "</table></div><div class=card><h2>Hospitals</h2><table><tr><th>Hospital</th><th class=num>Free beds</th><th>Facilities</th></tr>";
        for (auto& hs : live.hosp) h << "<tr><td>" << nodeName(live, hs.node) << "</td><td class=num>" << hs.beds << "</td><td>" << facStr(hs.fac) << "</td></tr>";
        h << "</table></div></div><div><div class=card><h2>Route history</h2><table><tr><th>#</th><th>Priority</th><th>Scene</th><th>Ambulance</th><th>Hospital</th><th class=num>To scene</th><th class=num>To hospital</th><th class=num>Total</th></tr>";
        for (auto& t : trips) {
            if (t.ok) h << "<tr><td>" << t.no << "</td><td>" << PRIO_NAME[t.em.prio] << "</td><td>" << nodeName(live, t.em.node) << "</td><td>" << t.ambName << "</td><td>" << t.hospName
                        << "</td><td class=num>" << fmt(t.toScene.cost, 1) << "</td><td class=num>" << fmt(t.toHosp.cost, 1) << "</td><td class=num><b>" << fmt(t.total(), 1) << " min</b></td></tr>";
            else h << "<tr><td>" << t.no << "</td><td>" << PRIO_NAME[t.em.prio] << "</td><td>" << nodeName(live, t.em.node) << "</td><td colspan=5 class=no>" << t.message << "</td></tr>";
        }
        h << "</table></div><div class=card><h2>How to read these pages</h2><p class=mut style='margin:0'>Use the buttons at the top to switch pages. On the Map and Analysis pages, pick an emergency tab to switch the details. "
          << "Edit the traffic or block roads in the C++ program (menu 4 and 5), dispatch again, then regenerate the pages (menu 10). "
          << "Travel times are simulated from the input file. This is a teaching project, not a live dispatch system.</p></div></div></div></div></body></html>";
        return h.str();
    }

    
    if (page == 1) {
        h << "<div class=wide style='padding-top:6px'><div>";
        for (size_t k = 0; k < trips.size(); k++) {
            const Trip& t = trips[k];
            h << "<div class='trip t" << k << "'>";
            if (!t.ok) { h << "<div class=card><h2>Emergency #" << t.no << "</h2><p class=no>" << t.message << "</p></div></div>"; continue; }
            h << "<div class=card><h2>Algorithm comparison · Emergency #" << t.no << " · " << nodeName(live, t.ambIdx >= 0 ? snap.amb[t.ambIdx].node : 0) << " → " << nodeName(live, t.em.node) << "</h2><table><tr><th>Algorithm</th><th class=num>Cost</th><th class=num>Explored</th><th class=num>Edge checks</th><th class=num>Time</th></tr>";
            for (auto& a : t.algos)
                h << "<tr><td>" << a.first << "</td><td class=num>" << fmt(a.second.cost, 1) << "</td><td class=num>" << a.second.explored << "</td><td class=num>" << a.second.edgeChecks << "</td><td class=num>" << tmStr(a.second.us) << "</td></tr>";
            h << "</table><p class=mut style='font-size:12px;margin:8px 0 0'>All four must report the same cost. Floyd-Warshall computes every pair at once, so it does far more work for one query.</p></div></div>";
        }
        h << "<div class=card><h2>Execution time vs graph size (random graphs, average of 10 queries)</h2>" << perfChart(bench) << "</div>";
        h << "</div><div>";
        if (!bench.empty()) {
            h << "<div class=card><h2>Benchmark data</h2><div style=\"overflow-x:auto\"><table><tr><th class=num>V</th><th class=num>E</th><th class=num>Dijkstra</th><th class=num>Bidirectional</th><th class=num>Bellman-Ford</th><th class=num>Floyd-Warshall</th><th class=num>Nodes explored (Dij / Bi)</th><th>Costs match</th></tr>";
            for (auto& r : bench)
                h << "<tr><td class=num>" << r.V << "</td><td class=num>" << r.E << "</td><td class=num>" << tmStr(r.dij) << "</td><td class=num>" << tmStr(r.bi) << "</td><td class=num>" << tmStr(r.bf)
                  << "</td><td class=num>" << (r.fw < 0 ? "skipped" : tmStr(r.fw)) << "</td><td class=num>" << fmt(r.expD, 0) << " / " << fmt(r.expB, 0) << "</td><td class='" << (r.ok ? "ok" : "no") << "'>" << (r.ok ? "yes" : "NO") << "</td></tr>";
            h << "</table></div></div>";
        }
        h << "</div><div><div class=card><h2>Critical roads (closing one disconnects the city)</h2>";
        if (bridges.empty()) h << "<p class=ok>None. The network survives any single road closure.</p>";
        for (int id : bridges) h << "<span class='pill a'>" << pretty(g.nodes[g.roads[id].u].name) << " ↔ " << pretty(g.nodes[g.roads[id].v].name) << "</span>";
        h << "</div></div></div></body></html>";
        return h.str();
    }

    
    h << "<main><div>";

    
    const char* TC[3] = {"#5b6f9a", "#f59e0b", "#ef4444"};
    h << "<div class=card><h2>City map · hover a road for details · routes switch with the tabs above</h2>"
      << "<svg viewBox='0 0 900 660' width='100%' role='img' aria-label='City road map with ambulance routes'>"
      << "<defs><pattern id='grid' width='40' height='40' patternUnits='userSpaceOnUse'><path d='M40 0H0V40' fill='none' stroke='#16213a' stroke-width='1'/></pattern></defs>"
      << "<rect width='900' height='660' rx='10' fill='#0c1426'/><rect width='900' height='660' rx='10' fill='url(#grid)'/>";
    set<int> bridgeSet(bridges.begin(), bridges.end());
    ostringstream lab;   // labels are drawn after the routes so they stay readable
    for (int id = 0; id < g.m(); id++) {
        const Road& e = g.roads[id];
        const Node &a = g.nodes[e.u], &b = g.nodes[e.v];
        string col = e.blocked ? "#ef4444" : TC[e.traffic];
        h << "<g class='road'><line x1='" << a.x << "' y1='" << a.y << "' x2='" << b.x << "' y2='" << b.y << "' stroke='" << col << "' stroke-width='3.5' stroke-linecap='round'"
          << (e.blocked ? " stroke-dasharray='3 7'" : "") << "/><line x1='" << a.x << "' y1='" << a.y << "' x2='" << b.x << "' y2='" << b.y << "' stroke='rgba(0,0,0,0)' stroke-width='16'/>"
          << "<title>" << pretty(a.name) << " ↔ " << pretty(b.name) << ": " << fmt(e.base, 1) << " min base, " << (e.blocked ? "BLOCKED" : string(TRAFFIC_NAME[e.traffic]) + " traffic ×" + fmt(TRAFFIC_MULT[e.traffic], 1) + " = " + fmt(g.w(id), 1) + " min")
          << (bridgeSet.count(id) ? " · critical road (bridge)" : "") << "</title></g>";
        double mx = (a.x + b.x) / 2, my = (a.y + b.y) / 2;
        if (!e.blocked) lab << "<text class='wl' x='" << fmt(mx, 1) << "' y='" << fmt(my + 3, 1) << "' text-anchor='middle'>" << fmt(g.w(id), 1) << "</text>";
        else lab << "<text x='" << fmt(mx, 1) << "' y='" << fmt(my + 5, 1) << "' text-anchor='middle' fill='#ef4444' font-size='16' font-weight='700'>✕</text>";
        if (bridgeSet.count(id)) {
            double qx = a.x + (b.x - a.x) * 0.3, qy = a.y + (b.y - a.y) * 0.3;
            lab << "<path d='M" << fmt(qx, 1) << "," << fmt(qy - 7, 1) << " l7,7 -7,7 -7,-7z' fill='#fb923c' stroke='#0a1020'><title>Critical road: closing it disconnects part of the city</title></path>";
        }
    }

    for (size_t k = 0; k < trips.size(); k++) {
        const Trip& t = trips[k];
        if (!t.ok) continue;
        h << "<g class='trip t" << k << "' fill='none' stroke-linecap='round' stroke-linejoin='round'>";
        if (t.alts.size() >= 3) h << "<polyline points='" << ptsStr(g, t.alts[2].path) << "' stroke='#a78bfa' stroke-width='4' stroke-dasharray='9 7'/>";
        if (t.alts.size() >= 2) h << "<polyline points='" << ptsStr(g, t.alts[1].path) << "' stroke='#f59e0b' stroke-width='4' stroke-dasharray='9 7'/>";
        if (t.reroute.found) h << "<polyline points='" << ptsStr(g, t.reroute.path) << "' stroke='#f472b6' stroke-width='3' stroke-dasharray='2 8'/>";
        h << "<polyline points='" << ptsStr(g, t.toHosp.path) << "' stroke='#22d3ee' stroke-width='5'/>"
          << "<polyline points='" << ptsStr(g, t.toScene.path) << "' stroke='#22c55e' stroke-width='6' style='filter:drop-shadow(0 0 5px #22c55e)'/>";
        if (t.blockedRoad >= 0) {
            const Road& e = g.roads[t.blockedRoad];
            double mx = (g.nodes[e.u].x + g.nodes[e.v].x) / 2, my = (g.nodes[e.u].y + g.nodes[e.v].y) / 2;
            h << "<g transform='translate(" << fmt(mx, 1) << "," << fmt(my, 1) << ")'><circle r='11' fill='#0a1020' stroke='#ef4444' stroke-width='2'/><path d='M-4,-4L4,4M4,-4L-4,4' stroke='#ef4444' stroke-width='2.5'/>"
              << "<title>Road blocked in the rerouting demo</title></g>";
        }
        h << "</g>";
    }
    h << lab.str();
    
    set<int> hospNodes;
    for (auto& hs : snap.hosp) hospNodes.insert(hs.node);
    for (int i = 0; i < g.n(); i++) {
        const Node& nd = g.nodes[i];
        if (hospNodes.count(i)) {
            string info;
            for (auto& hs : snap.hosp) if (hs.node == i) info = to_string(hs.beds) + " free beds · " + facStr(hs.fac);
            h << "<g transform='translate(" << nd.x << "," << nd.y << ")'><title>" << pretty(nd.name) << ": " << info << "</title><circle r='12' fill='#fff' stroke='#ef4444' stroke-width='3'/>"
              << "<path d='M-5,0H5M0,-5V5' stroke='#ef4444' stroke-width='3'/><text class='nl' y='-18'>" << pretty(nd.name) << "</text></g>";
        } else {
            h << "<g transform='translate(" << nd.x << "," << nd.y << ")'><title>" << pretty(nd.name) << " (junction " << i << ")</title><circle r='8' fill='#0d1530' stroke='#60a5fa' stroke-width='2.5'/><text class='nl' y='24'>" << pretty(nd.name) << "</text></g>";
        }
    }
    for (auto& a : snap.amb) {
        const Node& nd = g.nodes[a.node];
        h << "<g transform='translate(" << fmt(nd.x - 22, 1) << "," << fmt(nd.y - 34, 1) << ")'><title>" << a.name << " base at " << pretty(nd.name) << "</title><rect width='44' height='17' rx='5' fill='#1d4ed8'/>"
          << "<text x='22' y='12.5' text-anchor='middle' fill='#fff' font-size='10.5' font-weight='700'>" << a.name << "</text></g>";
    }
    
    for (size_t k = 0; k < trips.size(); k++) {
        const Trip& t = trips[k];
        if (!t.ok) continue;
        const Node &sc = g.nodes[t.em.node], &am = g.nodes[snap.amb[t.ambIdx].node], &ho = g.nodes[live.hosp[t.hospIdx].node];
        double dur = max(6.0, t.total() * 0.9);
        h << "<g class='trip t" << k << "'>"
          << "<circle cx='" << am.x << "' cy='" << am.y << "' r='15' fill='none' stroke='#22c55e' stroke-width='3'/>"
          << "<circle cx='" << ho.x << "' cy='" << ho.y << "' r='18' fill='none' stroke='#22d3ee' stroke-width='3'/>"
          << "<circle cx='" << sc.x << "' cy='" << sc.y << "' r='9' fill='#ef4444'><title>Accident scene</title></circle>"
          << "<circle cx='" << sc.x << "' cy='" << sc.y << "' r='10' fill='none' stroke='#ef4444' stroke-width='2'><animate attributeName='r' values='10;26;10' dur='1.8s' repeatCount='indefinite'/><animate attributeName='opacity' values='1;0;1' dur='1.8s' repeatCount='indefinite'/></circle>"
          << "<g><circle r='9' fill='#fff' stroke='#0a1020' stroke-width='2'/><path d='M-5,0H5M0,-5V5' stroke='#ef4444' stroke-width='3'/>"
          << "<animateMotion dur='" << fmt(dur, 1) << "s' repeatCount='indefinite' path='" << motionPath(g, t.toScene.path, t.toHosp.path) << "'/></g></g>";
    }
    h << "</svg><div class=legend style='margin-top:10px'>"
      << "<span><i style='border-color:#22c55e'></i>Ambulance → scene (best)</span><span><i style='border-color:#f59e0b;border-top-style:dashed'></i>2nd best route</span>"
      << "<span><i style='border-color:#a78bfa;border-top-style:dashed'></i>3rd best route</span><span><i style='border-color:#22d3ee'></i>Scene → hospital</span>"
      << "<span><i style='border-color:#f472b6;border-top-style:dotted'></i>Rerouted after block</span><br>"
      << "<span><i style='border-color:#5b6f9a'></i>Low traffic ×1.0</span><span><i style='border-color:#f59e0b'></i>Moderate ×1.5</span><span><i style='border-color:#ef4444'></i>Heavy ×2.5</span>"
      << "<span><b style='color:#ef4444'>✕</b> Blocked road</span><span><b style='color:#fb923c'>◆</b> Critical road (bridge)</span><span>Numbers on roads = effective minutes</span></div></div>";

    h << "</div><div>";


    h << "<div class=card><div class=stats><div class=stat><b>" << g.n() << "</b><span>Junctions</span></div><div class=stat><b>" << g.m() << "</b><span>Roads</span></div>"
      << "<div class=stat><b>" << live.hosp.size() << "</b><span>Hospitals</span></div><div class=stat><b>" << live.amb.size() << "</b><span>Ambulances</span></div></div></div>";
    for (size_t k = 0; k < trips.size(); k++) {
        const Trip& t = trips[k];
        h << "<div class='trip t" << k << "'>";
        if (!t.ok) { h << "<div class=card><h2>Emergency #" << t.no << "</h2><p class=no>" << t.message << "</p></div></div>"; continue; }
        h << "<div class=card><h2>Emergency #" << t.no << " · " << PRIO_NAME[t.em.prio] << " · accident at " << nodeName(live, t.em.node) << " · needs " << t.em.need << "</h2>"
          << "<div class='stats big' style='grid-template-columns:repeat(3,1fr)'><div class=stat><b class=ok>" << fmt(t.toScene.cost, 1) << "</b><span>min to scene</span></div>"
          << "<div class=stat><b style='color:#22d3ee'>" << fmt(t.toHosp.cost, 1) << "</b><span>min to hospital</span></div><div class=stat><b>" << fmt(t.total(), 1) << "</b><span>total minutes</span></div></div>"
          << "<p style='margin:12px 0 4px'><b>" << t.ambName << "</b> goes to the scene, then to <b>" << t.hospName << "</b>.</p>"
          << "<div class=mut style='font-size:12px'>Ambulance route</div>" << chips(g, t.toScene.path, "g")
          << "<div class=mut style='font-size:12px;margin-top:6px'>Hospital route</div>" << chips(g, t.toHosp.path, "c") << "</div>";

        h << "<div class=card><h2>Ambulance selection (multi-source Dijkstra)</h2><table><tr><th>Ambulance</th><th>Waiting at</th><th class=num>ETA</th><th></th></tr>";
        for (auto& o : t.ambOpts)
            h << "<tr" << (o.name == t.ambName ? " class=sel" : "") << "><td>" << o.name << "</td><td>" << nodeName(live, o.node) << "</td><td class=num>" << fmt(o.eta, 1) << " min</td><td class=ok>" << (o.name == t.ambName ? "✔ selected" : "") << "</td></tr>";
        h << "</table></div><div class=card><h2>Smart hospital selection</h2><table><tr><th>Hospital</th><th class=num>ETA</th><th class=num>Beds</th><th>Facilities</th><th>Decision</th></tr>";
        for (size_t i = 0; i < t.hospOpts.size(); i++) {
            auto& o = t.hospOpts[i];
            bool chosen = o.idx == t.hospIdx;
            h << "<tr" << (chosen ? " class=sel" : "") << "><td>" << nodeName(live, o.node) << (i == 0 ? " <span class=mut>(closest)</span>" : "") << "</td><td class=num>" << (o.eta >= INF ? "--" : fmt(o.eta, 1) + " min") << "</td><td class=num>" << o.beds
              << "</td><td>" << o.fac << "</td><td class='" << (chosen ? "ok" : o.eligible ? "mut" : "no") << "'>" << (chosen ? "✔ fastest eligible" : o.eligible ? "eligible" : "✖ " + o.reason) << "</td></tr>";
        }
        h << "</table></div><div class=card><h2>Alternative routes (Yen's K-shortest paths)</h2>";
        const char* AC[3] = {"#22c55e", "#f59e0b", "#a78bfa"};
        const char* AN[3] = {"Best", "2nd best", "3rd best"};
        for (size_t i = 0; i < t.alts.size(); i++)
            h << "<div><span class=dot style='background:" << AC[i] << "'></span><b>" << AN[i] << ": " << fmt(t.alts[i].cost, 1) << " min</b> " << chips(g, t.alts[i].path, i == 0 ? "g" : i == 1 ? "a" : "p") << "</div>";
        if (t.blockedRoad >= 0) {
            const Road& e = g.roads[t.blockedRoad];
            h << "<p style='margin:12px 0 4px'><b>Dynamic rerouting:</b> if <b>" << pretty(g.nodes[e.u].name) << " ↔ " << pretty(g.nodes[e.v].name) << "</b> is blocked, ";
            if (t.reroute.found) h << "the new fastest route takes <b>" << fmt(t.reroute.cost, 1) << " min</b> (+" << fmt(t.reroute.cost - t.toScene.cost, 1) << ").</p>" << chips(g, t.reroute.path, "r");
            else h << "<b class=no>the scene becomes unreachable.</b></p>";
        }
        h << "</div></div>";
    }
    h << "</div></main></div></body></html>";
    return h.str();
}


inline string buildReport(const City& live, const vector<Trip>& trips, const vector<BenchRow>& bench, const vector<int>& bridges) {
    const Graph& g = live.g;
    ostringstream r;
    r << "# Smart Ambulance Route Optimization - Run Report\n\n"
      << "Junctions: " << g.n() << " | Roads: " << g.m() << " | Hospitals: " << live.hosp.size() << " | Ambulances: " << live.amb.size() << "\n\n## Dispatch results (priority order)\n\n"
      << "| # | Priority | Scene | Ambulance | Hospital | To scene (min) | To hospital (min) | Total (min) |\n|---|---|---|---|---|---|---|---|\n";
    for (auto& t : trips) {
        if (t.ok) r << "| " << t.no << " | " << PRIO_NAME[t.em.prio] << " | " << nodeName(live, t.em.node) << " | " << t.ambName << " | " << t.hospName << " | " << fmt(t.toScene.cost) << " | " << fmt(t.toHosp.cost) << " | " << fmt(t.total()) << " |\n";
        else r << "| " << t.no << " | " << PRIO_NAME[t.em.prio] << " | " << nodeName(live, t.em.node) << " | - | - | - | - | " << t.message << " |\n";
    }
    for (auto& t : trips) {
        if (!t.ok) continue;
        r << "\n### Emergency #" << t.no << " - routes\n\n- Ambulance route: ";
        for (size_t i = 0; i < t.toScene.path.size(); i++) r << (i ? " -> " : "") << nodeName(live, t.toScene.path[i]);
        r << "\n- Hospital route: ";
        for (size_t i = 0; i < t.toHosp.path.size(); i++) r << (i ? " -> " : "") << nodeName(live, t.toHosp.path[i]);
        r << "\n";
        for (size_t k = 1; k < t.alts.size(); k++) { r << "- Alternative " << k + 1 << " (" << fmt(t.alts[k].cost) << " min): "; for (size_t i = 0; i < t.alts[k].path.size(); i++) r << (i ? " -> " : "") << nodeName(live, t.alts[k].path[i]); r << "\n"; }
        if (t.blockedRoad >= 0) r << "- Reroute if " << nodeName(live, g.roads[t.blockedRoad].u) << " - " << nodeName(live, g.roads[t.blockedRoad].v) << " is blocked: " << (t.reroute.found ? fmt(t.reroute.cost) + " min" : "unreachable") << "\n";
        r << "\n| Algorithm | Cost | Explored | Edge checks | Time | Complexity |\n|---|---|---|---|---|---|\n";
        for (auto& a : t.algos) r << "| " << a.first << " | " << fmt(a.second.cost) << " | " << a.second.explored << " | " << a.second.edgeChecks << " | " << tmStr(a.second.us, false) << " | " << complexity(a.first) << " |\n";
    }
    r << "\n## Critical roads (Tarjan bridges)\n\n";
    if (bridges.empty()) r << "None.\n";
    for (int id : bridges) r << "- " << nodeName(live, g.roads[id].u) << " - " << nodeName(live, g.roads[id].v) << "\n";
    if (!bench.empty()) {
        r << "\n## Performance on random graphs (average of 10 queries)\n\n| V | E | Dijkstra | Bidirectional | Bellman-Ford | Floyd-Warshall | Explored Dij / Bi | Costs match |\n|---|---|---|---|---|---|---|---|\n";
        for (auto& b : bench)
            r << "| " << b.V << " | " << b.E << " | " << tmStr(b.dij, false) << " | " << tmStr(b.bi, false) << " | " << tmStr(b.bf, false) << " | " << (b.fw < 0 ? "skipped" : tmStr(b.fw, false)) << " | " << fmt(b.expD, 0) << " / " << fmt(b.expB, 0) << " | " << (b.ok ? "yes" : "NO") << " |\n";
    }
    r << "\nNote: simulated data. Not a real dispatch system.\n";
    return r.str();
}

inline bool writeFile(const string& name, const string& text) {
    ofstream f(name, ios::binary);
    if (!f) return false;
    f << text;
    return true;
}
inline string historyCsv(const City& live, const vector<Trip>& trips) {
    ostringstream s;
    s << "trip,priority,scene,ambulance,hospital,to_scene_min,to_hospital_min,total_min,reroute_cost_min,status_trace\n";
    for (auto& t : trips)
        if (t.ok) s << t.no << "," << PRIO_NAME[t.em.prio] << "," << nodeName(live, t.em.node) << "," << t.ambName << "," << t.hospName << "," << fmt(t.toScene.cost) << "," << fmt(t.toHosp.cost) << "," << fmt(t.total()) << ","
                    << (t.reroute.found ? fmt(t.reroute.cost) : "unreachable") << "," << t.trace << "\n";
    return s.str();
}
inline string benchCsv(const vector<BenchRow>& bench) {
    ostringstream s;
    s << "V,E,dijkstra_us,bidirectional_us,bellman_ford_us,floyd_warshall_us,explored_dijkstra,explored_bidirectional,costs_match\n";
    for (auto& b : bench) s << b.V << "," << b.E << "," << fmt(b.dij, 2) << "," << fmt(b.bi, 2) << "," << fmt(b.bf, 2) << "," << (b.fw < 0 ? "" : fmt(b.fw, 2)) << "," << fmt(b.expD, 1) << "," << fmt(b.expB, 1) << "," << (b.ok ? "yes" : "no") << "\n";
    return s.str();
}
