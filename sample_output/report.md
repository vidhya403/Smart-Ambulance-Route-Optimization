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
| Dijkstra (heap) | 5.00 | 2 | 4 | 1.0 us | O((V+E) log V) |
| Bidirectional Dijkstra | 5.00 | 1 | 4 | 3.7 us | O((V+E) log V), ~half the nodes |
| Bellman-Ford | 5.00 | 20 | 288 | 1.5 us | O(V·E) |
| Floyd-Warshall | 5.00 | 20 | 8000 | 18.5 us | O(V³) |

### Emergency #2 - routes

- Ambulance route: Saibaba Colony -> Gandhipuram
- Hospital route: Gandhipuram -> Ganapathy -> Ganapathy Hosp
- Alternative 2 (11.00 min): Saibaba Colony -> RS Puram -> Gandhipuram
- Alternative 3 (13.00 min): Saibaba Colony -> Ganapathy -> Gandhipuram
- Reroute if Saibaba Colony - Gandhipuram is blocked: 11.00 min

| Algorithm | Cost | Explored | Edge checks | Time | Complexity |
|---|---|---|---|---|---|
| Dijkstra (heap) | 5.00 | 2 | 4 | 0.5 us | O((V+E) log V) |
| Bidirectional Dijkstra | 5.00 | 1 | 4 | 0.9 us | O((V+E) log V), ~half the nodes |
| Bellman-Ford | 5.00 | 20 | 144 | 0.8 us | O(V·E) |
| Floyd-Warshall | 5.00 | 20 | 8000 | 9.2 us | O(V³) |

### Emergency #3 - routes

- Ambulance route: Race Course -> Ukkadam -> Podanur -> Singanallur Hosp -> Singanallur
- Hospital route: Singanallur -> Singanallur Hosp
- Alternative 2 (22.50 min): Race Course -> Town Hall -> Hopes College -> Singanallur
- Alternative 3 (26.00 min): Race Course -> Ukkadam -> Ukkadam Hosp -> Podanur -> Singanallur Hosp -> Singanallur
- Reroute if Ukkadam - Podanur is blocked: 22.50 min

| Algorithm | Cost | Explored | Edge checks | Time | Complexity |
|---|---|---|---|---|---|
| Dijkstra (heap) | 22.00 | 17 | 58 | 1.8 us | O((V+E) log V) |
| Bidirectional Dijkstra | 22.00 | 13 | 50 | 2.1 us | O((V+E) log V), ~half the nodes |
| Bellman-Ford | 22.00 | 20 | 360 | 1.4 us | O(V·E) |
| Floyd-Warshall | 22.00 | 20 | 8000 | 10.3 us | O(V³) |

## Critical roads (Tarjan bridges)

- Ganapathy - Ganapathy Hosp

## Performance on random graphs (average of 10 queries)

| V | E | Dijkstra | Bidirectional | Bellman-Ford | Floyd-Warshall | Explored Dij / Bi | Costs match |
|---|---|---|---|---|---|---|---|
| 50 | 149 | 4.4 us | 3.2 us | 4.1 us | 155.4 us | 25 / 13 | yes |
| 100 | 299 | 9.9 us | 4.0 us | 16.0 us | 987.8 us | 58 / 16 | yes |
| 200 | 599 | 15.9 us | 5.1 us | 24.6 us | 6.03 ms | 80 / 19 | yes |
| 400 | 1199 | 57.5 us | 10.9 us | 71.4 us | 50.32 ms | 251 / 37 | yes |
| 800 | 2399 | 95.7 us | 14.9 us | 100.5 us | skipped | 407 / 48 | yes |

Note: simulated data. Not a real dispatch system.
