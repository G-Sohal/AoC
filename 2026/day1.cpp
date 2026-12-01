#include<bits/stdc++.h>
using namespace std;

#define ll long long

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string s; 
    unordered_map<int, int> um;
    while(cin>>s) {
        int num = stoi(s);
        if(um.find(num) != um.end()) um[num]++;
        else um[num] = 1;
    }
    int a = 0, b = 0, c = 0;
    // pt 1
    // int f = 0, g = 0, h = 0;
    // for(auto& p : um) {
    //     if(p.second >= f) {
    //         h = g;
    //         g = f;
    //         f = p.second;
    //         c = b;
    //         b = a;
    //         a = p.first;
    //     }
    //     else if(p.second >= g) {
    //         h = g;
    //         g = p.second;
    //         c = b;
    //         b = p.first;
    //     }
    //     else if(p.second >= h) {
    //         h = p.second;
    //         c = p.first;
    //     }
    // }
    //pt2
    int f = um.size(), g = um.size(), h = um.size();
    for(auto& p : um) {
        if(p.second <= f) {
            h = g;
            g = f;
            f = p.second;
            c = b;
            b = a;
            a = p.first;
        }
        else if(p.second <= g) {
            h = g;
            g = p.second;
            c = b;
            b = p.first;
        }
        else if(p.second <= h) {
            h = p.second;
            c = p.first;
        }
    }
    cout<<a*b*c;
}