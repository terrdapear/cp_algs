#include <bits/stdc++.h>

// inspired from cp algorithms

using namespace std;
using ll = long long;
using vll = vector<ll>;

int B;

struct Query{
    int l, r, idx;
    bool operator<(Query other) const {
        return make_pair(l / B, r) < make_pair(other.l / B, other.r);
    }
};

// TODO: declare the array and the data structure here

void rem(int idx){
    // TODO: remove value at idx from data structure
}
void add(int idx){
    // TODO: add value at idx from data structure
}
ll get_ans(){
    // TODO: extract the current answer of the data structure
}

vll mos(vector<Query>& queries){
// offline range queries in O(n^2/B + qB + q log q) time

    // TODO: initialize B = max(1, (int)(n / sqrt(max(1, (int)queries.size()))));
    // complexity simplifies to O(n sqrt q)

    vll answers(queries.size());
    sort(queries.begin(),queries.end());

    // TODO: initialize data structure

    int l = 0;
    int r = -1;

    for (Query q : queries){
        while (l > q.l) add(--l);
        while (r < q.r) add(++r);
        while (l < q.l) rem(l++);
        while (r > q.r) rem(r--);
        answers[q.idx] = get_ans();
    }
    return answers;
}