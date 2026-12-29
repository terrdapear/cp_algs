#include <bits/stdc++.h>

using namespace std;
using ll = long long;
using vll = vector<long long>;

using u64 = uint64_t;
using u128 = __uint128_t;

const u64 M = (1ULL << 61) - 1;
mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());
const u64 B = uniform_int_distribution<u64>(300, M - 1)(rng);

u64 mod(u128 x){
    u64 res = (u64)(x >> 61) + (u64)(x & M);
    return res >= M ? res - M : res;
}

struct Hash{ // 0-indexed
    vector<u64> h, p;

    Hash(const string& s){
    // constructs in O(n) time
        int n = s.size();
        h.assign(n + 1, 0);
        p.assign(n + 1, 1);
        for (int i=0; i<n; i++){
            h[i + 1] = mod((u128)h[i]*B + (unsigned char)s[i] + 1);
            p[i + 1] = mod((u128)p[i]*B);
        }
    }

    u64 get(int l, int r){
    // hash of s[l..r] inclusive in O(1) time
        u64 sub = mod((u128)h[l]*p[r - l + 1]);
        u64 res = h[r + 1] + M - sub;
        return res >= M ? res - M: res;
    }
};