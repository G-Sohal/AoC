#include<iostream>
#include <sstream>
#include<string>
#include <set>
#include <unordered_map>
#include<vector>
#include <algorithm>
#include <cmath>
#include <queue>

using namespace std;

using ll = long long;

struct node {
    int idx;
    int x = -1, y = -1, z = -1;
};

struct edge {
    int u, v;
    long double dist;

    bool operator<(const edge& e) {
        return (dist < e.dist);
    }
};

unordered_map<int, node> um; 

class UnionFind {
public:
    vector<int> parent;
    vector<int> size;
    int num_sets = 0;
    UnionFind(int n) {
        parent.resize(n);
        size.resize(n, 1);
        num_sets = n;
        for(int i=0; i<n; i++) parent[i] = i;
    }

    // void make_set(int i) {
    //     parent[i] = i;
    // }

    int find_set(int i) {
        if(parent[i] == i) return i;
        parent[i] = find_set(parent[i]);
        return parent[i];
    }

    bool union_sets(int i, int j) {
        int pi = find_set(i);
        int pj = find_set(j);

        if(pi != pj) {
            if(size[pi] < size[pj]) swap(pi, pj);
            parent[pj] = pi;
            size[pi] += size[pj];
            num_sets--;
            return true;
        }
        return false;
    }
};

long double distance(int i, int j) {
    ll x = um[i].x - um[j].x;
    ll y = um[i].y - um[j].y;
    ll z = um[i].z - um[j].z;
    ll sq = x*x + y*y + z*z;
    return sqrt(sq); // prop hi h
}