#include <queue>
#include <utility>
#include <vector>

using namespace std;
using vi = vector<int>;

const int INF = 1e9;

// param: adjacency list, source vertices
pair<vi,vi> bfs(const vector<vi>& g, const vi& s){
// returns distances, parents from source(s) s
    int n = g.size();
    vi d(n, INF), p(n, -1);
    queue<int> q;

    for (int u : s){
        if (d[u] == 0) continue;
        d[u] = 0;
        q.push(u);
    }

    while (!q.empty()){
        int u = q.front();
        q.pop();
        
        for (int v : g[u]){
            if (d[v]==INF){
                d[v] = d[u] + 1;
                p[v] = u;
                q.push(v);
            }
        }
    }

    return {std::move(d),std::move(p)};
}