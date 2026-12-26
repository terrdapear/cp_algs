#include <bits/stdc++.h>

using namespace std;
using ll = long long;
using vll = vector<long long>;

struct SqrtDecomposition{ // indices are 0-indexed
    static constexpr ll ID; // add: 0, min: INF, max: -INF
    // TODO: declare identity value ID =

    int n, B;
    vll a, blocks;    
    ll ans;

    SqrtDecomposition(const vll& arr){           
    // constructor
        a = arr;
        n = a.size();
        B = max(1, (int)sqrt(n));

        blocks.assign((n + B - 1) / B, ID);        

        for (int i = 0; i < n; i++){
            int b = i / B;
            // TODO: precompute blocks
        }
    }

    void assign(int x, ll y){                    
    // a[x] = y and updates block accordingly
        int b = x / B;
        ll old = a[x];
        a[x] = y;

        // TODO: update block b
        // O(1) for invertible operations  block += (y - old);
        // O(sqrt n) for non-invertible    reprocess the entire block
        //                                 i = b*B to min(n, (b+1)*B)
    }

    void add(int idx){
        // TODO: add value at idx to ans
    }

    void add_block(int b){
        // TODO: add block b to ans
    }

    ll query(int l, int r){                      
    // range query over a[l..r] inclusive in O(N/B + B) time
        int b1 = l / B, b2 = r / B;

        ans = ID;

        if (b1 == b2){
            for (int i = l; i <= r; i++){
                add(i);                     
            }
            return ans;
        }

        for (int i = l; i < (b1 + 1) * B; i++) add(i);                       
        for (int b = b1 + 1; b < b2; b++) add_block(b);                
        for (int i = b2 * B; i <= r; i++) add(i);                          

        return ans;
    }
};