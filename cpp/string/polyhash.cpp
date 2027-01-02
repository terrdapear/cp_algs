#include <bits/stdc++.h>

using namespace std;
using ll = long long;
using vll = vector<long long>;

// very loosely inspired from tourist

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
    string s;
    vector<u64> h;

    Hash(const string& str) : s(str){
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

    int lcp(int l1, int r1, const Hash& o, int l2, int r2) const {
    // lcp length of s[l1..r1] and o.s[l2..r2] inclusive in O(log n) amortized time
        int len1 = r1 - l1 + 1, len2 = r2 - l2 + 1;
        int lo = 0, hi = min(len1, len2);
        while (lo < hi){
            int mid = (lo + hi + 1) / 2;
            if (get(l1, l1 + mid - 1) == o.get(l2, l2 + mid - 1)) lo = mid;
            else hi = mid - 1;
        }
        return lo;
    }

    int lcp(int l1, int r1, int l2, int r2) const {
    // lcp length of s[l1..r1] and s[l2..r2] inclusive in O(log n) amortized time
        return lcp(l1, r1, *this, l2, r2);
    }

    int cmp(int l1, int r1, const Hash& o, int l2, int r2) const {
    // -1 if s[l1..r1] < o.s[l2..r2], 0 if equal, 1 if greater in O(log n) amortized time
        int len1 = r1 - l1 + 1, len2 = r2 - l2 + 1;
        int l = lcp(l1, r1, o, l2, r2);
        if (l == min(len1, len2)) return (len1 > len2) - (len1 < len2);
        unsigned char c1 = s[l1 + l], c2 = o.s[l2 + l];
        return (c1 > c2) - (c1 < c2);
    }

    int cmp(int l1, int r1, int l2, int r2) const {
    // -1 if s[l1..r1] < s[l2..r2], 0 if equal, 1 if greater in O(log n) amortized time
        return cmp(l1, r1, *this, l2, r2);
    }
};