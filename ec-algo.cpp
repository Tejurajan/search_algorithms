
/*
All-in-one C++ program implementing 14 search algorithms on a small directed weighted graph.
Algorithms included:
 1. BMS  (Greedy Best-First / Best-First using heuristic)
 2. BFS
 3. DFS (no history - limited depth to avoid infinite loops)
 4. BFS-then-DFS hybrid (BFS to depth d then DFS from frontier)
 5. DFS + History (standard DFS avoiding revisits)
 6. BFS + History (standard BFS - same as BFS here)
 7. Hill Climbing (local greedy by heuristic)
 8. Beam Search (beam width k)
 9. Oracle (enumerate all simple paths, pick best by cost)
10. Branch & Bound (Dijkstra / uniform-cost style)
11. Branch & Bound + Estimated Heuristic (priority by f = g + h)
12. A* (g + h)
13. Uniform Cost Search (same as Dijkstra)
14. Iterative Deepening DFS (IDDFS)

Graph from the conversation:
 S -> A (1), S -> B (4)
 A -> B (2), A -> C (5), A -> G (12)
 B -> C (2)
 C -> G (3)
 Heuristics: S=7, A=6, B=2, C=1, G=0

Compile:
    g++ -std=c++17 -O2 search_all.cpp -o search_all

Run:
    ./search_all

This prints a compact summary for each algorithm (expanded order, path found, cost).
*/

#include <bits/stdc++.h>
using namespace std;

struct Edge { string to; int cost; };

map<string, vector<Edge>> GRAPH;
map<string,int> H;
string START = "S", GOAL = "G";

// ----------------------------- utilities -----------------------------
int path_cost(const vector<string>& path) {
    if (path.size() < 2) return 0;
    int c = 0;
    for (size_t i=0;i+1<path.size();++i) {
        const string &u = path[i], &v = path[i+1];
        bool found=false;
        for (auto &e : GRAPH[u]) if (e.to==v) { c += e.cost; found=true; break; }
        if (!found) return INT_MAX/4;
    }
    return c;
}

vector<string> reconstruct_parent_map(const unordered_map<string,string>& parent, const string &goal) {
    vector<string> path;
    string cur = goal;
    if (parent.find(cur)==parent.end()) {
        // maybe goal is start
        if (cur==START) return {START};
        return {};
    }
    while (cur!="") {
        path.push_back(cur);
        auto it = parent.find(cur);
        if (it==parent.end()) break;
        cur = it->second;
        if (cur=="" ) break;
    }
    reverse(path.begin(), path.end());
    return path;
}

void print_summary(const string &name, const vector<string>& expanded, const vector<string>& path) {
    cout << left << setw(30) << name;
    // expanded preview
    string exp_preview;
    for (size_t i=0;i<expanded.size() && i<6;i++) {
        if (i) exp_preview += ",";
        exp_preview += expanded[i];
    }
    if (expanded.size()>6) exp_preview += "...";
    cout << setw(24) << exp_preview;
    if (!path.empty()) {
        cout << setw(20);
        for (size_t i=0;i<path.size();++i) {
            if (i) cout << "->";
            cout << path[i];
        }
        cout << setw(8) << path_cost(path);
    } else {
        cout << setw(20) << "None" << setw(8) << "INF";
    }
    cout << "\n";
}

// ----------------------------- 1. BMS (Greedy Best-First using h) -----------------------------
tuple<vector<string>, vector<string>> best_first_search() {
    // priority by h(n) smallest
    vector<string> expanded;
    unordered_map<string,string> parent;
    unordered_set<string> visited;
    using P = pair<int,string>;
    priority_queue<P, vector<P>, greater<P>> pq;
    pq.push({H[START], START});
    while (!pq.empty()) {
        auto [hv, cur] = pq.top(); pq.pop();
        if (visited.count(cur)) continue;
        visited.insert(cur);
        expanded.push_back(cur);
        if (cur==GOAL) break;
        for (auto &e : GRAPH[cur]) {
            if (!visited.count(e.to)) {
                pq.push({H[e.to], e.to});
                if (parent.find(e.to)==parent.end()) parent[e.to]=cur;
            }
        }
    }
    vector<string> path = reconstruct_parent_map(parent, GOAL);
    return {expanded, path};
}

// ----------------------------- 2. BFS -----------------------------
tuple<vector<string>, vector<string>> bfs() {
    vector<string> expanded;
    unordered_map<string,string> parent;
    unordered_set<string> visited;
    queue<string> q;
    visited.insert(START); q.push(START); parent[START]="";
    while (!q.empty()) {
        string cur = q.front(); q.pop();
        expanded.push_back(cur);
        if (cur==GOAL) break;
        for (auto &e : GRAPH[cur]) {
            if (!visited.count(e.to)) {
                visited.insert(e.to);
                parent[e.to]=cur;
                q.push(e.to);
            }
        }
    }
    vector<string> path = reconstruct_parent_map(parent, GOAL);
    return {expanded,path};
}

// ----------------------------- 3. DFS (no history) - limited depth -----------------------------
tuple<vector<string>, vector<string>> dfs_no_history(int max_depth=50) {
    vector<string> expanded;
    vector<string> found_path;
    function<bool(vector<string>&)> dfs = [&](vector<string>& path)->bool{
        string cur = path.back();
        expanded.push_back(cur);
        if (cur==GOAL) { found_path = path; return true; }
        if ((int)path.size() > max_depth) return false;
        for (auto &e : GRAPH[cur]) {
            path.push_back(e.to);
            if (dfs(path)) return true;
            path.pop_back();
        }
        return false;
    };
    vector<string> startv = {START};
    dfs(startv);
    return {expanded, found_path};
}

// ----------------------------- 4. BFS-then-DFS hybrid -----------------------------
tuple<vector<string>, vector<string>> bfs_then_dfs(int depth_d = 1) {
    vector<string> expanded;
    unordered_map<string,string> parent;
    unordered_set<string> visited;
    queue<pair<string,int>> q;
    visited.insert(START); q.push({START,0});
    vector<string> frontier;
    while (!q.empty()) {
        auto [cur,d] = q.front(); q.pop();
        expanded.push_back(cur);
        if (d==depth_d) {
            frontier.push_back(cur);
            continue;
        }
        for (auto &e : GRAPH[cur]) {
            if (!visited.count(e.to)) {
                visited.insert(e.to);
                parent[e.to]=cur;
                q.push({e.to,d+1});
            }
        }
    }
    // From each frontier, DFS (with simple cycle avoidance by path)
    for (auto &start_node : frontier) {
        stack<vector<string>> st;
        st.push(vector<string>{start_node});
        while (!st.empty()) {
            auto path = st.top(); st.pop();
            string cur = path.back();
            if (cur==GOAL) {
                // stitch path-to-frontier
                vector<string> path_to_frontier;
                if (start_node==START) path_to_frontier = {START};
                else path_to_frontier = reconstruct_parent_map(parent, start_node);
                vector<string> full = path_to_frontier;
                for (size_t i=1;i<path.size();++i) full.push_back(path[i]);
                return {expanded, full};
            }
            for (auto &e : GRAPH[cur]) {
                if (find(path.begin(), path.end(), e.to)==path.end()) {
                    auto np = path; np.push_back(e.to);
                    st.push(np);
                }
            }
        }
    }
    return {expanded, {}};
}

// ----------------------------- 5. DFS + History -----------------------------
tuple<vector<string>, vector<string>> dfs_with_history() {
    vector<string> expanded;
    unordered_map<string,string> parent;
    unordered_set<string> visited;
    function<bool(const string&)> dfs = [&](const string& cur)->bool{
        visited.insert(cur);
        expanded.push_back(cur);
        if (cur==GOAL) return true;
        for (auto &e : GRAPH[cur]) {
            if (!visited.count(e.to)) {
                parent[e.to] = cur;
                if (dfs(e.to)) return true;
            }
        }
        return false;
    };
    parent[START] = "";
    dfs(START);
    vector<string> path = reconstruct_parent_map(parent, GOAL);
    return {expanded, path};
}

// ----------------------------- 6. BFS + History (same as BFS here) -----------------------------
tuple<vector<string>, vector<string>> bfs_with_history() { return bfs(); }

// ----------------------------- 7. Hill Climbing (local greedy by heuristic) -----------------------------
tuple<vector<string>, vector<string>> hill_climbing() {
    vector<string> expanded;
    unordered_set<string> visited;
    unordered_map<string,string> parent;
    string cur = START;
    parent[START] = "";
    expanded.push_back(cur);
    visited.insert(cur);
    while (cur != GOAL) {
        // choose neighbor with smallest h (best)
        string best = "";
        int best_h = INT_MAX;
        for (auto &e : GRAPH[cur]) {
            if (!visited.count(e.to) && H[e.to] < best_h) {
                best_h = H[e.to];
                best = e.to;
            }
        }
        if (best=="" ) {
            // no unvisited neighbors -> stuck
            return {expanded, {}};
        }
        parent[best] = cur;
        cur = best;
        visited.insert(cur);
        expanded.push_back(cur);
    }
    vector<string> path = reconstruct_parent_map(parent, GOAL);
    return {expanded,path};
}

// ----------------------------- 8. Beam Search -----------------------------
tuple<vector<string>, vector<string>> beam_search(int k=1, int max_depth=10) {
    if (k<=0) k=1;
    vector<string> expanded;
    vector<vector<string>> beams = { {START} };
    for (int depth=0; depth<max_depth; ++depth) {
        // check goal
        for (auto &p : beams) if (!p.empty() && p.back()==GOAL) return {expanded,p};
        vector<vector<string>> candidates;
        for (auto &p : beams) {
            string last = p.back();
            expanded.push_back(last);
            for (auto &e : GRAPH[last]) {
                if (find(p.begin(), p.end(), e.to) == p.end()) { // avoid cycles in a beam path
                    auto np = p; np.push_back(e.to);
                    candidates.push_back(np);
                }
            }
        }
        if (candidates.empty()) break;
        // sort by heuristic of last node (lower h better)
        sort(candidates.begin(), candidates.end(), [&](const vector<string>& a, const vector<string>& b){
            return H.at(a.back()) < H.at(b.back());
        });
        beams.clear();
        for (int i=0;i< (int)min((int)candidates.size(), k); ++i) beams.push_back(candidates[i]);
    }
    for (auto &p : beams) if (!p.empty() && p.back()==GOAL) return {expanded,p};
    return {expanded, {}};
}

// ----------------------------- 9. Oracle (enumerate all simple paths) -----------------------------
tuple<vector<string>, vector<string>> oracle_all_paths(int max_len=20) {
    vector<string> expanded_nodes;
    vector<vector<string>> results;
    function<void(vector<string>&)> dfs = [&](vector<string>& path){
        string cur = path.back();
        // record expanded node in sequence (for "expanded nodes" listing)
        if (find(expanded_nodes.begin(), expanded_nodes.end(), cur)==expanded_nodes.end())
            expanded_nodes.push_back(cur);
        if (cur==GOAL) { results.push_back(path); return; }
        if ((int)path.size() > max_len) return;
        for (auto &e : GRAPH[cur]) {
            if (find(path.begin(), path.end(), e.to) == path.end()) {
                path.push_back(e.to);
                dfs(path);
                path.pop_back();
            }
        }
    };
    vector<string> p0 = {START};
    dfs(p0);
    if (results.empty()) return {expanded_nodes, {}};
    auto best = results[0];
    int bestc = path_cost(best);
    for (auto &pt : results) {
        int c = path_cost(pt);
        if (c < bestc) { best = pt; bestc = c; }
    }
    return {expanded_nodes, best};
}

// ----------------------------- 10. Branch & Bound (Dijkstra-like) -----------------------------
tuple<vector<string>, vector<string>> branch_and_bound_oracle() {
    vector<string> expanded;
    unordered_map<string,string> parent;
    unordered_map<string,int> best_g;
    using T = pair<int, vector<string>>; // g, path
    auto cmp = [](const T &a, const T &b){ return a.first > b.first; };
    priority_queue<T, vector<T>, decltype(cmp)> pq(cmp);
    pq.push({0, {START}});
    best_g[START]=0;
    while (!pq.empty()) {
        auto [g, path] = pq.top(); pq.pop();
        string cur = path.back();
        expanded.push_back(cur);
        if (cur==GOAL) return {expanded, path};
        for (auto &e : GRAPH[cur]) {
            int ng = g + e.cost;
            if (!best_g.count(e.to) || ng < best_g[e.to]) {
                best_g[e.to] = ng;
                auto np = path; np.push_back(e.to);
                pq.push({ng, np});
            }
        }
    }
    return {expanded, {}};
}

// ----------------------------- 11. Branch & Bound + Estimated Heuristic (priority by f=g+h) -----------------------------
tuple<vector<string>, vector<string>> branch_and_bound_with_h() {
    vector<string> expanded;
    unordered_map<string,string> parent;
    unordered_map<string,int> best_g;
    struct Node { int f; int g; vector<string> path; };
    auto cmp = [](const Node &a, const Node &b){ return a.f > b.f; };
    priority_queue<Node, vector<Node>, decltype(cmp)> pq(cmp);
    pq.push({H[START], 0, {START}});
    best_g[START]=0;
    while (!pq.empty()) {
        auto node = pq.top(); pq.pop();
        auto path = node.path;
        int g = node.g;
        string cur = path.back();
        expanded.push_back(cur);
        if (cur==GOAL) return {expanded, path};
        if (best_g.count(cur) && g>best_g[cur]) continue;
        for (auto &e : GRAPH[cur]) {
            int ng = g + e.cost;
            if (!best_g.count(e.to) || ng < best_g[e.to]) {
                best_g[e.to] = ng;
                auto np = path; np.push_back(e.to);
                int f = ng + H[e.to];
                pq.push({f, ng, np});
            }
        }
    }
    return {expanded, {}};
}

// ----------------------------- 12. A* -----------------------------
tuple<vector<string>, vector<string>> a_star() {
    vector<string> expanded;
    unordered_map<string,string> parent;
    unordered_map<string,int> gscore;
    struct Item { int f; int g; string node; string parent; };
    auto cmp = [](const Item &a, const Item &b){ return a.f > b.f || (a.f==b.f && a.g>b.g); };
    priority_queue<Item, vector<Item>, decltype(cmp)> pq(cmp);
    pq.push({H[START], 0, START, ""});
    gscore[START]=0;
    while (!pq.empty()) {
        auto it = pq.top(); pq.pop();
        string cur = it.node;
        int g = it.g;
        string par = it.parent;
        if (parent.find(cur)==parent.end()) parent[cur]=par;
        if (find(expanded.begin(), expanded.end(), cur)==expanded.end()) expanded.push_back(cur);
        if (cur==GOAL) break;
        if (g > gscore[cur]) continue; // outdated
        for (auto &e : GRAPH[cur]) {
            int ng = g + e.cost;
            if (!gscore.count(e.to) || ng < gscore[e.to]) {
                gscore[e.to] = ng;
                parent[e.to] = cur;
                int f = ng + H[e.to];
                pq.push({f, ng, e.to, cur});
            }
        }
    }
    vector<string> path = reconstruct_parent_map(parent, GOAL);
    return {expanded, path};
}

// ----------------------------- 13. Uniform Cost Search (Dijkstra) -----------------------------
tuple<vector<string>, vector<string>> uniform_cost_search() {
    // identical to branch_and_bound_oracle
    return branch_and_bound_oracle();
}

// ----------------------------- 14. Iterative Deepening DFS -----------------------------
tuple<vector<string>, vector<string>> iddfs(int max_depth_limit=20) {
    vector<string> expanded_global;
    vector<string> found_path;
    function<bool(const string&,int,vector<string>&,unordered_set<string>&)> dfs_limited;
    dfs_limited = [&](const string &cur, int depth, vector<string> &path, unordered_set<string> &inpath)->bool{
        expanded_global.push_back(cur);
        if (cur==GOAL) { found_path = path; return true; }
        if (depth==0) return false;
        for (auto &e : GRAPH[cur]) {
            if (!inpath.count(e.to)) {
                path.push_back(e.to);
                inpath.insert(e.to);
                if (dfs_limited(e.to, depth-1, path, inpath)) return true;
                path.pop_back();
                inpath.erase(e.to);
            }
        }
        return false;
    };
    for (int depth=0; depth<=max_depth_limit; ++depth) {
        vector<string> path = {START};
        unordered_set<string> inpath = {START};
        if (dfs_limited(START, depth, path, inpath)) break;
    }
    return {expanded_global, found_path};
}

// ----------------------------- run all and print summary -----------------------------
int main(){
    // build graph as per conversation
    GRAPH.clear();
    GRAPH["S"] = { {"A",1}, {"B",4} };
    GRAPH["A"] = { {"B",2}, {"C",5}, {"G",12} };
    GRAPH["B"] = { {"C",2} };
    GRAPH["C"] = { {"G",3} };
    GRAPH["G"] = { };

    H.clear();
    H["S"]=7; H["A"]=6; H["B"]=2; H["C"]=1; H["G"]=0;

    cout << "\nRunning 14 algorithms on the graph (S->...->G):\n\n";
    cout << left << setw(30) << "Algorithm" << setw(24) << "Expanded Order (prefix)" << setw(20) << "Path Found" << setw(8) << "Cost" << "\n";
    cout << string(86,'-') << "\n";

    auto res1 = best_first_search();     print_summary("1. BMS (Best-First)", get<0>(res1), get<1>(res1));
    auto res2 = bfs();                   print_summary("2. BFS", get<0>(res2), get<1>(res2));
    auto res3 = dfs_no_history(50);      print_summary("3. DFS (no history)", get<0>(res3), get<1>(res3));
    auto res4 = bfs_then_dfs(1);         print_summary("4. BFS-then-DFS (d=1)", get<0>(res4), get<1>(res4));
    auto res5 = dfs_with_history();      print_summary("5. DFS + History", get<0>(res5), get<1>(res5));
    auto res6 = bfs_with_history();      print_summary("6. BFS + History", get<0>(res6), get<1>(res6));
    auto res7 = hill_climbing();         print_summary("7. Hill Climbing", get<0>(res7), get<1>(res7));
    auto res8 = beam_search(1, 10);      print_summary("8. Beam Search (k=1)", get<0>(res8), get<1>(res8));
    auto res9 = oracle_all_paths();      print_summary("9. Oracle (exhaustive)", get<0>(res9), get<1>(res9));
    auto res10 = branch_and_bound_oracle(); print_summary("10. Branch & Bound (oracle)", get<0>(res10), get<1>(res10));
    auto res11 = branch_and_bound_with_h(); print_summary("11. B&B + Estimated h", get<0>(res11), get<1>(res11));
    auto res12 = a_star();               print_summary("12. A*", get<0>(res12), get<1>(res12));
    auto res13 = uniform_cost_search();  print_summary("13. Uniform Cost Search", get<0>(res13), get<1>(res13));
    auto res14 = iddfs(10);              print_summary("14. Iterative Deepening DFS", get<0>(res14), get<1>(res14));

    cout << "\nNote: 'Expanded Order (prefix)' shows the first few expanded nodes for brevity.\n";
    cout << "Cost is the sum of edge weights along the reported path (INF if no path found).\n\n";
    return 0;
}

