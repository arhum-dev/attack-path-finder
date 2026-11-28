
#include <iostream>
#include <string>
#include <vector>
#include <queue>
#include <unordered_map>
#include <algorithm>
#include <fstream>
#include <cstdlib>
using namespace std;

// Graph: machine -> list of (next machine, weight)
typedef unordered_map<string, vector<pair<string, int> > > Graph;
Graph graph;

// Add a connection between two machines
void addEdge(string from, string to, int w) {
    graph[from].push_back(make_pair(to, w));
    graph[to];  // Ensure the destination machine exists
}

// Check whether a machine exists in the network
bool machineExists(string name) {
    return graph.count(name) > 0;
}

// ---------- File Input ----------
bool loadFromFile(string filename) {
    ifstream in(filename.c_str());
    if (!in) {
        cout << "Error: " << filename << " not found!\n";
        return false;
    }
    string from, to;
    int w;
    int count = 0;
    while (in >> from >> to >> w) {
        addEdge(from, to, w);
        count++;
    }
    in.close();
    if (count == 0) {
        cout << "Error: No valid connections found in " << filename << ".\n";
        return false;
    }
    cout << "Connections loaded: " << count << " (" << filename << ")\n";
    return true;
}

// ---------- File Output (Save Network) ----------
void saveToFile(string filename) {
    ofstream out(filename.c_str());
    Graph::iterator it;
    for (it = graph.begin(); it != graph.end(); ++it)
        for (size_t i = 0; i < it->second.size(); i++)
            out << it->first << " " << it->second[i].first << " "
                << it->second[i].second << "\n";
    out.close();
    cout << "Network saved in " << filename << endl;
}

// ---------- Display Network ----------
void showNetwork() {
    cout << "\n--- Network ---\n";
    Graph::iterator it;
    for (it = graph.begin(); it != graph.end(); ++it) {
        cout << it->first << " -> ";
        if (it->second.empty()) cout << "(No connections)";
        for (size_t i = 0; i < it->second.size(); i++)
            cout << it->second[i].first << "(" << it->second[i].second << ") ";
        cout << endl;
    }
}

// ---------- BFS: Fewest Steps ----------
void findShortestPath(string start, string target) {
    queue<string> q;
    unordered_map<string, string> parent;
    q.push(start);
    parent[start] = "";

    while (!q.empty()) {
        string cur = q.front(); q.pop();
        if (cur == target) break;
        for (size_t i = 0; i < graph[cur].size(); i++) {
            string next = graph[cur][i].first;
            if (!parent.count(next)) {
                parent[next] = cur;
                q.push(next);
            }
        }
    }

    if (!parent.count(target)) {
        cout << "No path found\n";
        return;
    }

    vector<string> path;
    for (string at = target; at != ""; at = parent[at]) path.push_back(at);
    reverse(path.begin(), path.end());

    for (size_t i = 0; i < path.size(); i++)
        cout << path[i] << (i + 1 < path.size() ? " -> " : "\n");
    cout << "Steps: " << path.size() - 1 << endl;
}

// ---------- DFS: All Paths with Cost ----------
void dfs(string cur, string target, vector<string> &path,
         unordered_map<string, bool> &visited, int &count, int cost) {
    path.push_back(cur);
    visited[cur] = true;

    if (cur == target) {
        count++;
        cout << "Path " << count << ": ";
        for (size_t i = 0; i < path.size(); i++)
            cout << path[i] << (i + 1 < path.size() ? " -> " : "");
        cout << "  (Risk cost: " << cost << ")\n";
    } else {
        for (size_t i = 0; i < graph[cur].size(); i++) {
            string next = graph[cur][i].first;
            int w = graph[cur][i].second;
            if (!visited[next])
                dfs(next, target, path, visited, count, cost + w);
        }
    }

    path.pop_back();
    visited[cur] = false;
}

void findAllPaths(string start, string target) {
    vector<string> path;
    unordered_map<string, bool> visited;
    int count = 0;
    dfs(start, target, path, visited, count, 0);
    cout << "Total paths: " << count << endl;
}

// ---------- Dijkstra: Lowest Risk Path ----------
void findEasiestPath(string start, string target) {
    typedef pair<int, string> P;
    priority_queue<P, vector<P>, greater<P> > pq;  // Min heap
    unordered_map<string, int> dist;
    unordered_map<string, string> parent;

    dist[start] = 0;
    parent[start] = "";
    pq.push(make_pair(0, start));

    while (!pq.empty()) {
        P top = pq.top(); pq.pop();
        int d = top.first;
        string cur = top.second;

        if (d > dist[cur]) continue;
        if (cur == target) break;

        for (size_t i = 0; i < graph[cur].size(); i++) {
            string next = graph[cur][i].first;
            int w = graph[cur][i].second;
            if (!dist.count(next) || d + w < dist[next]) {
                dist[next] = d + w;
                parent[next] = cur;
                pq.push(make_pair(dist[next], next));
            }
        }
    }

    if (!dist.count(target)) {
        cout << "No path found\n";
        return;
    }

    vector<string> path;
    for (string at = target; at != ""; at = parent[at]) path.push_back(at);
    reverse(path.begin(), path.end());

    for (size_t i = 0; i < path.size(); i++)
        cout << path[i] << (i + 1 < path.size() ? " -> " : "\n");
    cout << "Total risk cost: " << dist[target] << endl;
}

// ---------- Defense Analysis ----------
int countDfs(string cur, string target, unordered_map<string, bool> &visited) {
    if (cur == target) return 1;
    visited[cur] = true;
    int total = 0;
    for (size_t i = 0; i < graph[cur].size(); i++) {
        string next = graph[cur][i].first;
        if (!visited[next])
            total += countDfs(next, target, visited);
    }
    visited[cur] = false;
    return total;
}

// Count all possible paths between two machines
int countPaths(string start, string target) {
    unordered_map<string, bool> visited;
    return countDfs(start, target, visited);
}

// Remove a connection from the network
void removeEdge(string from, string to) {
    vector<pair<string, int> > &v = graph[from];
    for (size_t i = 0; i < v.size(); i++) {
        if (v[i].first == to) {
            v.erase(v.begin() + i);
            return;
        }
    }
}

// Identify critical connections in the network
void defenseAnalysis(string start, string target) {
    cout << "Paths before defense: " << countPaths(start, target) << "\n\n";

    vector<pair<string, pair<string, int> > > edges;
    Graph::iterator it;
    for (it = graph.begin(); it != graph.end(); ++it)
        for (size_t i = 0; i < it->second.size(); i++)
            edges.push_back(make_pair(it->first, it->second[i]));

    int criticalCount = 0;
    for (size_t i = 0; i < edges.size(); i++) {
        string from = edges[i].first;
        string to = edges[i].second.first;
        int w = edges[i].second.second;

        removeEdge(from, to);                       // Temporarily block the connection
        int left = countPaths(start, target);       // Count the remaining paths
        graph[from].push_back(make_pair(to, w));    // Restore the connection

        cout << "Block " << from << " -> " << to << " : " << left << " path(s) left";
        if (left == 0) {
            cout << "   <-- CRITICAL LINK";
            criticalCount++;
        }
        cout << endl;
    }
    cout << "\nCritical links found: " << criticalCount << endl;
}

// ---------- Run All Analysis ----------
void runAnalysis(string start, string target) {
    cout << "Shortest attack path (BFS, fewest steps):\n";
    findShortestPath(start, target);

    cout << "\nAll attack paths (DFS):\n";
    findAllPaths(start, target);

    cout << "\nEasiest attack path (Dijkstra):\n";
    findEasiestPath(start, target);

    cout << "\nDefense analysis:\n";
    defenseAnalysis(start, target);
}

// ---------- Menu ----------
void printMenu() {
    cout << "\n===== ATTACK PATH FINDER =====\n";
    cout << "1. Show network\n";
    cout << "2. Add connection\n";
    cout << "3. Shortest attack path (BFS)\n";
    cout << "4. All attack paths (DFS)\n";
    cout << "5. Easiest attack path (Dijkstra)\n";
    cout << "6. Defense analysis\n";
    cout << "7. Save full report to a file\n";
    cout << "8. Save network to a file\n";
    cout << "9. Load another network file\n";
    cout << "0. Exit\n";
    cout << "Choice: ";
}

// ---------- Main Function ----------
int main() {
    loadFromFile("network.txt");

    int choice;
    string s, t;

    do {
        printMenu();
        cin >> choice;

        if (cin.fail()) {          // Handle non-numeric input
            cin.clear();
            cin.ignore(1000, '\n');
            choice = -1;
        }

        if (choice == 1) {
            showNetwork();
        }
        else if (choice == 2) {
            string a, b;
            int w;
            cout << "Enter From, To and Weight (Example: WebServer Database 3): ";
            cin >> a >> b >> w;

            if (cin.fail() || w <= 0) {
                cin.clear();
                cin.ignore(1000, '\n');
                cout << "Invalid input!\n";
            } else {
                addEdge(a, b, w);
                cout << "Connection added successfully.\n";
            }
        }
        else if (choice >= 3 && choice <= 6) {
            cout << "Enter start machine: ";
            cin >> s;
            cout << "Enter target machine: ";
            cin >> t;
            cout << endl;

            if (!machineExists(s) || !machineExists(t)) {
                cout << "Machine not found in the network. Check the spelling and capitalization.\n";
            } else {
                if (choice == 3) findShortestPath(s, t);
                if (choice == 4) findAllPaths(s, t);
                if (choice == 5) findEasiestPath(s, t);
                if (choice == 6) defenseAnalysis(s, t);
            }
        }
        else if (choice == 7) {
            string fn;
            cout << "Enter start machine: ";
            cin >> s;
            cout << "Enter target machine: ";
            cin >> t;
            cout << "Enter report file name (Example: report_example2.txt): ";
            cin >> fn;

            if (!machineExists(s) || !machineExists(t)) {
                cout << "Machine not found in the network. Check the spelling and capitalization.\n";
            } else {
                ofstream out(fn.c_str());
                streambuf *oldBuf = cout.rdbuf(out.rdbuf());
                runAnalysis(s, t);
                cout.rdbuf(oldBuf);
                out.close();
                cout << "Report saved in " << fn << endl;
            }
        }
        else if (choice == 8) {
            string fn;
            cout << "Enter network file name (Example: network.txt): ";
            cin >> fn;
            saveToFile(fn);
        }
        else if (choice == 9) {
            string fn;
            cout << "Enter network file name (Example: network_example2.txt): ";
            cin >> fn;

            Graph backup = graph;      // Create a backup in case loading fails
            graph.clear();

            if (!loadFromFile(fn)) {
                graph = backup;
                cout << "Previous network has been restored.\n";
            }
        }
        else if (choice != 0) {
            cout << "Invalid option. Please try again.\n";
        }

    } while (choice != 0);

    cout << "Goodbye!\n";
    return 0;
}
