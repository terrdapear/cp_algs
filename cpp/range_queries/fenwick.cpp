#include <bits/stdc++.h>

using namespace std;
using ll = long long;
using vll = vector<long long>;

struct FenwickTree{ // indices are 0-indexed
    int n;
    vll a,T;

    FenwickTree(const vll& arr){
    // constructor
        a = arr;
        n = a.size();
        T.assign(n+1,0);

        for (int i=0; i<n; i++) T[i + 1] = a[i];

        for (int i=1; i<n+1; i++){
            int p = i + (i & -i);
            if (p <= n){
                T[p] += T[i];
            }
        }
    }

    ll sum(int x){ // recall in a diff array, sum(x) = a[x]
    // prefix sum over a[0..x] inclusive
        x += 1;
        ll s = 0;
        while (x > 0){
            s += T[x];
            x -= (x & -x);
        }
        return s;
    }

    void add(int x, ll delta){
    // a[x] += delta and updates tree accordingly
        a[x] += delta;
        x += 1;
        while (x <= n){
            T[x] += delta;
            x += (x & -x);
        }
    }

    void assign(int x, ll y){
    // a[x] = y and updates tree accordingly
        ll delta = y - a[x];
        add(x, delta);
    }

    ll query(int l, int r){
    // range sum over a[l..r] inclusive
        return sum(r) - sum(l - 1);
    }

    void update(int l, int r, ll delta){
    // range updates a[l..r] if a is a difference array
        add(l, delta);
        if (r + 1 < n) add(r + 1, -delta);
    }    
};