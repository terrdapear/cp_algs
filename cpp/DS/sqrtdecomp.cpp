#include <vector>
#include <cmath>
#include <algorithm>
using namespace std;

using ll = long long;
using vll = vector<long long>;

struct SqrtDecomposition{ // indices are 0-indexed
    int n, B;
    vll a, sums;                                 

    SqrtDecomposition(const vll& arr){           
    // constructor
        a = arr;
        n = a.size();
        B = max(1, (int)sqrt(n));

        sums.assign((n + B - 1) / B, 0);          // identity / initial block value
        for (int i = 0; i < n; i++){
            sums[i / B] += a[i];                  // combine (sum / freq / min / max)
        }
    }

    void assign(int x, ll y){                    
    // a[x] = y and updates block accordingly
        int b = x / B;
        ll old = a[x];
        a[x] = y;
        sums[b] += (y - old);                     // invertible only
    }

    void add(int x, ll delta){
    // a[x] += delta and updates block accordingly
        a[x] += delta;
        sums[x / B] += delta;                     // 
    }

    ll query(int l, int r){                      
    // range query over a[l..r] inclusive
        int b1 = l / B, b2 = r / B;
        ll ans = 0;                               // identity value

        if (b1 == b2){
            for (int i = l; i <= r; i++){
                ans += a[i];                      // 
            }
            return ans;
        }

        for (int i = l; i < (b1 + 1) * B; i++){
            ans += a[i];                          // 
        }
        for (int b = b1 + 1; b < b2; b++){
            ans += sums[b];                       // 
        }
        for (int i = b2 * B; i <= r; i++){
            ans += a[i];                          // 
        }

        return ans;
    }
};