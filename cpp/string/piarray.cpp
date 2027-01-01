#include <bits/stdc++.h>

using namespace std;
using ll = long long;
using vll = vector<long long>;

using vi = vector<int>;

vi PiArray(const string& s){
// pi[i] = length of longest proper prefix
// of s[0..i] that matches a suffix of s[0..i]
    int n = s.size();
    vi pi(n, 0);
    for (int i=1; i<n; i++){
        int j = pi[i - 1];
        while (j>0 && s[i]!=s[j])
            j = pi[j - 1];
        if (s[i]==s[j]) 
            j++;
        pi[i] = j;
    }
    return pi;
}