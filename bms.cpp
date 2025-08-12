#include <bits/stdc++.h>
using namespace std;

class Graph {
    unordered_map<string, vector<string>> adj;

public:
    void addEdge(const string &u, const string &v) {
        adj[u].push_back(v);
        adj[v].push_back(u); // undirected
    }

    bool bidirectionalSearch(string start, string goal) {
        if (start == goal) {
            cout << "Start and Goal are the same: " << start << endl;
            return true;
        }

        unordered_set<string> visitedFromStart;
        unordered_set<string> visitedFromGoal;

        queue<string> qStart, qGoal;

        qStart.push(start);
        visitedFromStart.insert(start);

        qGoal.push(goal);
        visitedFromGoal.insert(goal);

        while (!qStart.empty() && !qGoal.empty()) {
            if (searchLevel(qStart, visitedFromStart, visitedFromGoal))
                return true;

            if (searchLevel(qGoal, visitedFromGoal, visitedFromStart))
                return true;
        }

        cout << "No path found between " << start << " and " << goal << endl;
        return false;
    }

private:
    bool searchLevel(queue<string> &q, unordered_set<string> &visitedThisSide, unordered_set<string> &visitedOtherSide) {
        int size = q.size();

        while (size--) {
            string current = q.front();
            q.pop();

            for (string neighbor : adj[current]) {
                if (visitedOtherSide.find(neighbor) != visitedOtherSide.end()) {
                    cout << "Path found meeting at: " << neighbor << endl;
                    return true;
                }

                if (visitedThisSide.find(neighbor) == visitedThisSide.end()) {
                    visitedThisSide.insert(neighbor);
                    q.push(neighbor);
                }
            }
        }
        return false;
    }
};

int main() {
    Graph g;

    // Example graph
    g.addEdge("A", "B");
    g.addEdge("A", "C");
    g.addEdge("B", "D");
    g.addEdge("C", "E");
    g.addEdge("D", "F");
    g.addEdge("E", "F");
    g.addEdge("F", "G");

    string start = "A", goal = "G";

    cout << "Bidirectional Search from " << start << " to " << goal << ":\n";
    g.bidirectionalSearch(start, goal);

    return 0;
}

