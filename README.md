# Attack Path Finder

A C++ DSA project that models a company network as a **weighted directed graph** and finds how an attacker can move from the Internet to a target machine (for example, the Database). It also shows which links the admin should defend first.

Built for the Data Structures & Algorithms course (Cyber Security, NUTECH).

![Dashboard](screenshot.png)

## Idea

Each machine is a **node**. A link means "if machine A is hacked, the attacker can reach machine B". The **weight** is how hard that step is (1 = very easy, 5 = hard).

```
Internet -> WebServer -> AppServer -> Database
                |             ^
                v             |
           EmployeePC -> AdminPC
```

## Features

| Feature | Algorithm | What it tells you |
|---|---|---|
| Shortest attack path | BFS | Path with the fewest steps |
| All attack paths | DFS + backtracking | Every route to the target, with risk cost |
| Easiest attack path | Dijkstra (min-heap) | Path with the lowest total risk |
| Defense analysis | Remove each link, recount paths | Critical links that stop the attacker completely |
| File input / output | `ifstream` / `ofstream` | Load `network.txt`, save `report.txt` |
| Console menu | Menu loop | Add links, run any analysis, save files |
| HTML dashboard | JavaScript | Graph drawing, attack animation, block-link simulator |

## Data structures used

- `unordered_map<string, vector<pair<string,int>>>` as the **adjacency list** (graph)
- `queue` for BFS
- `priority_queue` (min-heap) for Dijkstra
- `vector` for paths and edge lists
- `unordered_map` for `visited`, `parent` and `dist` tables
- Recursion with backtracking for DFS

## Files

| File | Purpose |
|---|---|
| `attack_path_v2.cpp` | Main C++ program |
| `network.txt` | Example 1: small network (6 machines), one link per line: `from to weight` |
| `network_large.txt` | Example 2: bigger network (11 machines, 7 attack paths) |
| `report.txt` | Generated analysis report for Example 1 |
| `report_large.txt` | Generated analysis report for Example 2 |
| `dashboard.html` | Browser dashboard (open it and load a network file) |
| `screenshot.png` | Dashboard screenshot for Example 1 |
| `screenshot_large.png` | Dashboard screenshot for Example 2 |

## Network file format

```
Internet WebServer 2
WebServer AppServer 5
WebServer EmployeePC 1
EmployeePC AdminPC 1
AdminPC AppServer 1
AppServer Database 2
```

## How to run

1. Compile with C++11 or newer (Dev C++ with `-std=c++11`, or `g++ -std=c++11 attack_path_v2.cpp -o attack`)
2. Keep `network.txt` in the same folder as the program
3. Run the program and use the menu

```
===== ATTACK PATH FINDER =====
1. Show network
2. Add connection
3. Shortest attack path (BFS)
4. All attack paths (DFS)
5. Easiest attack path (Dijkstra)
6. Defense analysis
7. Save full report to a file
8. Save network to a file
9. Load another network file
0. Exit
```

Machine names are case-sensitive: type `WebServer`, not `webserver`.

## Example 1: sample output (small network)

```
Shortest attack path (BFS, fewest steps):
Internet -> WebServer -> AppServer -> Database

All attack paths (DFS):
Path 1: Internet -> WebServer -> AppServer -> Database  (Risk cost: 9)
Path 2: Internet -> WebServer -> EmployeePC -> AdminPC -> AppServer -> Database  (Risk cost: 7)
Total paths: 2

Easiest attack path (Dijkstra):
Internet -> WebServer -> EmployeePC -> AdminPC -> AppServer -> Database
Total risk cost: 7

Defense analysis:
Block Internet -> WebServer : 0 path(s) left   <-- CRITICAL LINK
Block AppServer -> Database : 0 path(s) left   <-- CRITICAL LINK
```

The shortest path (3 steps, cost 9) is not the easiest one (5 steps, cost 7). An attacker prefers the lower cost, so the admin must look at risk, not just distance.

## Example 2: larger network (network_large.txt)

In the console menu choose **9** and type `network_large.txt` to load it.

- 7 attack paths from Internet to Database
- Shortest (BFS): `Internet -> Firewall -> WebServer -> AppServer -> Database` (4 steps, cost 13)
- Easiest (Dijkstra): `Internet -> Firewall -> WebServer -> EmployeePC -> AdminPC -> DomainController -> Database` (6 steps, cost 10)
- Critical link: `Internet -> Firewall` (every attack path goes through it)

![Example 2 dashboard](screenshot_large.png)

## Dashboard

Open `dashboard.html` in Chrome or Edge, press **Choose file**, and select `network.txt` or `network_large.txt`. You can also paste network text into the box.

- Red path = selected attack path, amber dashed link = critical link
- **Play attack** animates the attacker step by step
- Click any link to **block** it and see how many paths remain
- The dashboard reads the network file and recomputes the results in JavaScript. The C++ program is the main engine and the dashboard is a visual viewer.

## Complexity

- BFS: O(V + E)
- Dijkstra: O((V + E) log V)
- DFS (all paths): exponential in the worst case, fine for small networks
- Defense analysis: one path count per link

## Future work

- Per-machine vulnerability data (CVE scores) as edge weights
- Multiple targets and multiple entry points
- Export the C++ results directly to the dashboard

## Author

Arhum Imran, BS Cyber Security, NUTECH
