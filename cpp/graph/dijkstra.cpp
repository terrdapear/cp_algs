#include <functional> 
#include <queue>      
#include <utility>    
#include <vector>     

using namespace std;

using ll = long long;
using vi = vector<int>;
using vll = vector<ll>;
using pli = pair<ll, int>; 

const ll INF = 1e18;

// g is an adjacency list of (weight, vertex) pairs
// all pairs are (dist/weight, vertex)
pair<vll, vi> dijkstra(const vector<vector<pli>>& g, const vi& s) {
// returns {distances, parents} from source(s) s
    int n = g.size();
    vll d(n, INF);
    vi p(n, -1);

    priority_queue<pli, vector<pli>, greater<pli>> q;

    for (int u : s) {
        if (d[u] == 0) continue;
        d[u] = 0;
        q.emplace(0, u);
    }

    while (!q.empty()) {
        auto [dist, u] = q.top();
        q.pop();

        if (dist > d[u]) continue;

        for (auto [w, v] : g[u]) {
            ll new_d = dist + w;
            if (new_d < d[v]) {
                p[v] = u;
                d[v] = new_d;
                q.emplace(new_d, v);
            }
        }
    }

    return {std::move(d), std::move(p)};
}