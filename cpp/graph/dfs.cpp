#include <bits/stdc++.h>

using namespace std;
using vi = vector<int>;

void dfs(const vector<vi>& g, vector<bool>& visited, int u){
    visited[u] = true;
    for (int v : g[u]){
        if (!visited[v]){
            dfs(g, visited, v);
        }
    }
}