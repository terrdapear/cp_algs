#include <bits/stdc++.h>

using namespace std;
using ll = long long;
using vll = vector<long long>;

using vi = vector<int>;

vi piArray(const string& s){
// pi[i] = length of longest proper prefix
// of s that matches a substring ending at i
    int n = s.size();
    vi pi(n);
    pi[0] = 0;
    for (int i=1; i<n; i++){
        int j = p[i - 1];
        while (j>0 && s[i]!=s[j])
            j = pi[j-1];
        if (s[i]==s[j]) 
            j++;
        pi[i] = j;
    }
    return pi;
}