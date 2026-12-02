#include<bits/stdc++.h>
using namespace std;

#define ll long long

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    // char c;
    map<char, int> um;
    um['r'] = 0;
    um['o'] = 1;
    um['y'] = 2;
    um['g'] = 3;
    um['b'] = 4;
    um['v'] = 5;
    int dist = 0;
    // pt1
    // while(cin >> c) {
    //     if(um[c] == dist%6) dist += 6;
    //     else dist += ((6+um[c]) - dist%6)%6;
    // }
    // cout<<dist;
    // pt2
    string s; cin>>s;
    sort(s.begin(), s.end(), [&](char a, char b) {return (6 - um[a])%6 < (6 - um[b])%6;});
    for(char c : s) {
        if(um[c] == dist%6) dist += 6;
        else dist += ((6+um[c]) - dist%6)%6;
    }
    cout<<dist;
}