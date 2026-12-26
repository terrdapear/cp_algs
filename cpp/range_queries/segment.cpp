#include <bits/stdc++.h>

// inspired from errichto

using namespace std;
using ll = long long;
using vll = vector<ll>;

struct SegmentTree{ // indices are 0-indexed
    struct Node{
        // TODO: declare node fields
    };

    const Node ID = {}; // add: {0}, min: {INF}, max: {-INF}
    // TODO: declare identity value ID

    Node make_leaf(ll v){
        // TODO: convert single value into a leaf Node
    }

    Node merge(const Node& left, const Node& right){
        // TODO: return merged answer from left and right children
    }

    vector<Node> T;
    int n;

    SegmentTree(const vll& a){
    // constructor
        n = 1;
        while (n < a.size()) n *= 2;
        T.assign(2*n + 1, ID);

        for (int i=0; i<a.size(); i++) T[n + i] = make_leaf(a[i]);
        for (int i=n-1; i>0; i--){
            T[i] = merge(T[2*i], T[2*i + 1]);
        }
    }

    Node f(int node, int cl, int cr, int l, int r){
        if (l <= cl && cr <= r) return T[node];
        if (cr < l || r < cl) return ID;

        int mid = (cl + cr) / 2;
        int left = 2*node, right = left + 1;

        return merge(f(left, cl, mid, l, r),
                     f(right, mid + 1, cr, l, r));
    }

    Node query(int l, int r){
    // range query over a[l..r] inclusive in O(log n) time
        return f(1, 0, n-1, l, r);
    }

    void assign(int x, ll y){
    // a[x] = y and updates tree accordingly in O(log n) time
        int i = n + x;
        T[i] = make_leaf(y);
        while (i > 1){
            i/=2;
            T[i] = merge(T[2*i], T[2*i + 1]);
        }
    }
};