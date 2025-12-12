#include<iostream>
#include <sstream>
#include<string>
#include <unordered_map>
#include <set>
#include <vector>
using namespace std;

using ll = long long;

int count(int u, int p, int dest, vector<vector<int>>& adj, vector<int>& memo) {
    if(memo[u] != -1) return memo[u];

    int res = 0;
    if(u == dest) return 1;
    for(int v : adj[u]) {
        if(v == p) continue;
        res += count(v, u, dest, adj, memo);
    }
    memo[u] = res;
    return res;
}

int main() {
    string s;
    vector<string> input;
    set<string> nodes;
    while(getline(cin, s)) {
        if(s.empty()) break;
        input.push_back(s);
        for(char&c : s) if(c == ':') c = ' ';
        string t;
        stringstream ss(s);
        while(ss >> t) {
            nodes.insert(t);
        }
    }
    int n = nodes.size();
    unordered_map<string, int> um;
    int i = 0;
    for(string n : nodes) {
        um[n] = i;
        i++;
    }
    vector<vector<int>> adj(n);
    for(string s : input) {
        for(char&c : s) if(c == ':') c = ' ';
        string t;
        stringstream ss(s);
        bool start = true;
        int u;
        while(ss >> t) {
            if(start) {
                u = um[t];
                start = false;
            }
            else {
                adj[u].push_back(um[t]);
            }
        }
    }
    vector<int> memo(n, -1);
    cout<<count(um["you"], -1, um["out"], adj, memo)<<endl;
}