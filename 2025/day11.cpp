#include<iostream>
#include <sstream>
#include<string>
#include <unordered_map>
#include <set>
#include <vector>
#define int long long

using namespace std;

using ll = long long;

int count(int u, int fft, int dac, int p, int dest, vector<vector<int>>& adj, vector<int>& memo, vector<int>& memo_f, vector<int>& memo_d, vector<int>& memo_fd, bool fft_seen, bool dac_seen) {
    if(u == fft) fft_seen = true;
    if(u == dac) dac_seen = true;
    
    if(!fft_seen && !dac_seen && (memo_fd[u] != -1)) return memo_fd[u];
    if(fft_seen && !dac_seen && (memo_d[u] != -1)) return memo_d[u];
    if(!fft_seen && dac_seen && (memo_f[u] != -1)) return memo_f[u];
    if(fft_seen && dac_seen && (memo[u] != -1)) return memo[u];
    int res = 0;

    if(u == dest) {
        if(fft_seen && dac_seen) return 1;
        else return 0;
    }
    for(int v : adj[u]) {
        if(v == p) continue;
        res += count(v, fft, dac, u, dest, adj, memo, memo_f, memo_d, memo_fd, fft_seen, dac_seen);
    }
    // memo[u] = res;
    if(!fft_seen && !dac_seen) memo_fd[u] = res;
    else if(fft_seen && !dac_seen) memo_d[u] = res;
    else if(!fft_seen && dac_seen) memo_f[u] = res;
    else memo[u] = res;
    return res;
}

signed main() {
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
    vector<int> memo(n, -1), memo_f(n, -1), memo_d(n, -1), memo_fd(n, -1);
    // cout<<count(um["you"], -1, um["out"], adj, memo)<<endl;
    bool fft_seen = false, dac_seen = false;
    cout<<count(um["svr"], um["fft"], um["dac"], -1, um["out"], adj, memo, memo_f, memo_d, memo_fd, fft_seen, dac_seen);
}