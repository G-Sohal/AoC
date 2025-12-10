#include "day8.h"

int main() {
    string s;
    int n = 0;
    while(getline(cin, s)) {
        if(s.empty()) break;
        for(char &c : s) if(c == ',') c = ' ';
        stringstream ss(s);
        ll t;
        while(ss >> t) {
            if(um[n].x == -1) um[n].x = t;
            else if(um[n].y == -1) um[n].y = t;
            else um[n].z = t;
        }
        n++;
    }
    vector<edge> edges;
    for(int i=0; i<n; i++) {
        for(int j=(i+1); j<n; j++) {
            edges.push_back({i, j, distance(i, j)});
        }
    }
    sort(edges.rbegin(), edges.rend());
    // int iter = 1000;
    UnionFind uf(n);
    ll x1 = 1, x2 = 1;
    while(uf.num_sets > 1) {
        int i = edges.back().u;
        int j = edges.back().v;
        edges.pop_back();
        if(uf.find_set(i) != uf.find_set(j)) {
            uf.union_sets(i, j);
            x1 = um[i].x;
            x2 = um[j].x;
        }
    }
    cout << (x1 * x2) << endl;
    
    // vector<bool> done(n, false);
    // priority_queue<int> sizes;
    // for(int i=0; i<n; i++) {
    //     int j = uf.find_set(i);
    //     if(done[j] == false) {
    //         sizes.push(uf.size[j]);
    //         done[j] = true;
    //     }
    // }
    // ll res = 1;
    // iter = 3;
    // while(iter--) {
    //     res *= sizes.top();
    //     sizes.pop();
    // }
    // cout<<res<<endl;
}