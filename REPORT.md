# Smart Ambulance Route Optimization - Run Report

Junctions: 20 | Roads: 36 | Hospitals: 5 | Ambulances: 3

## Dispatch results (priority order)

| # | Priority | Scene | Ambulance | Hospital | To scene (min) | To hospital (min) | Total (min) |
|---|---|---|---|---|---|---|---|
| 1 | CRITICAL | Peelamedu | AMB-2 | Ganapathy Hosp | 5.00 | 23.00 | 28.00 |
| 2 | SERIOUS | Gandhipuram | AMB-1 | Ganapathy Hosp | 5.00 | 9.00 | 14.00 |
| 3 | MINOR | Singanallur | AMB-3 | Singanallur Hosp | 22.00 | 3.00 | 25.00 |

### Emergency #1 - routes

- Ambulance route: Hopes College -> Peelamedu
- Hospital route: Peelamedu -> Saravanampatti -> Ganapathy -> Ganapathy Hosp
- Alternative 2 (17.00 min): Hopes College -> Singanallur -> Peelamedu
- Alternative 3 (21.00 min): Hopes College -> Singanallur -> Airport -> Peelamedu
- Reroute if Hopes College - Peelamedu is blocked: 17.00 min

| Algorithm | Cost | Explored | Edge checks | Time | Complexity |
|---|---|---|---|---|---|
| Dijkstra (heap) | 5.00 | 2 | 4 | 2.5 us | O((V+E) log V) |
| Bidirectional Dijkstra | 5.00 | 1 | 4 | 3.4 us | O((V+E) log V), ~half the nodes |
| Bellman-Ford | 5.00 | 20 | 288 | 3.5 us | O(V·E) |
| Floyd-Warshall | 5.00 | 20 | 8000 | 40.3 us | O(V³) |

### Emergency #2 - routes

- Ambulance route: Saibaba Colony -> Gandhipuram
- Hospital route: Gandhipuram -> Ganapathy -> Ganapathy Hosp
- Alternative 2 (11.00 min): Saibaba Colony -> RS Puram -> Gandhipuram
- Alternative 3 (13.00 min): Saibaba Colony -> Ganapathy -> Gandhipuram
- Reroute if Saibaba Colony - Gandhipuram is blocked: 11.00 min

| Algorithm | Cost | Explored | Edge checks | Time | Complexity |
|---|---|---|---|---|---|
| Dijkstra (heap) | 5.00 | 2 | 4 | 3.5 us | O((V+E) log V) |
| Bidirectional Dijkstra | 5.00 | 1 | 4 | 3.4 us | O((V+E) log V), ~half the nodes |
| Bellman-Ford | 5.00 | 20 | 144 | 3.1 us | O(V·E) |
| Floyd-Warshall | 5.00 | 20 | 8000 | 65.6 us | O(V³) |

### Emergency #3 - routes

- Ambulance route: Race Course -> Ukkadam -> Podanur -> Singanallur Hosp -> Singanallur
- Hospital route: Singanallur -> Singanallur Hosp
- Alternative 2 (22.50 min): Race Course -> Town Hall -> Hopes College -> Singanallur
- Alternative 3 (26.00 min): Race Course -> Ukkadam -> Ukkadam Hosp -> Podanur -> Singanallur Hosp -> Singanallur
- Reroute if Ukkadam - Podanur is blocked: 22.50 min

| Algorithm | Cost | Explored | Edge checks | Time | Complexity |
|---|---|---|---|---|---|
| Dijkstra (heap) | 22.00 | 17 | 58 | 7.4 us | O((V+E) log V) |
| Bidirectional Dijkstra | 22.00 | 13 | 50 | 9.1 us | O((V+E) log V), ~half the nodes |
| Bellman-Ford | 22.00 | 20 | 360 | 4.8 us | O(V·E) |
| Floyd-Warshall | 22.00 | 20 | 8000 | 88.2 us | O(V³) |

## Critical roads (Tarjan bridges)

- Ganapathy - Ganapathy Hosp

Note: simulated data. Not a real dispatch system.
