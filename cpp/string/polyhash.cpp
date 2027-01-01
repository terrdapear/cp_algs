#include <bits/stdc++.h>

using namespace std;
using ll = long long;
using vll = vector<long long>;

using u64 = uint64_t;
using u128 = __uint128_t;

const u64 M = (1ULL << 61) - 1;
mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());
const u64 B = uniform_int_distribution<u64>(300, M - 1)(rng);

u64 mod(u128 x){ // mod(a + b) is fine
    u64 res = (u64)(x >> 61) + (u64)(x & M);
    return res >= M ? res - M : res;
}

u64 submod(u64 a, u64 b){
    return a >= b ? a - b : a + M - b;
}

u64 mulmod(u64 a, u64 b){
    return mod((u128)a * b);
}

// both give s[0]*B^(n-1) + ... + s[n-1]*B^0 (highest power on left)
u64 gethash(const string& s){
// hash of whole string in O(n) time
    u64 h = 0;
    for (char c : s){
        h = mod((u128)h*B + (unsigned char)c + 1);
    }
    return h;
}

vector<u64> pw = {1};
u64 get_pw(int k){
    while ((int)pw.size() <= k)
        pw.push_back(mulmod(pw.back(), B));
    return pw[k];
}

struct Hash{ // 0-indexed
    vector<u64> h;

    Hash(const string& s){
    // constructs in O(n) time
        int n = s.size();
        h.assign(n + 1, 0);
        for (int i=0; i<n; i++){
            h[i + 1] = mod((u128)h[i]*B + (unsigned char)s[i] + 1);
        }
    }

    u64 get(int l, int r) const {
    // hash of s[l..r] inclusive in O(1) amortized time
        return submod(h[r + 1], mulmod(h[l], get_pw(r - l + 1)));
    }
};