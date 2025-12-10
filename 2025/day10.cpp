#include<iostream>
#include<string>
#include<sstream>
#include<vector>

using namespace std;

using ll = long long;

int main() {
    string s;
    vector<pair<int, int>> coord;
    int n = 0;
    while(getline(cin, s)) {
        if(s.empty()) break;
        for(char &c: s) if(c == ',') c = ' ';
        stringstream ss(s);
        ll x = -1, y = -1, t;
        while(ss >> t) {
            if(x == -1) x = t;
            else y = t;
        }
        coord.push_back({x, y});
        n++;
    }
    ll area = 0LL;
    for(int i=0; i<n; i++) {
        for(int j=(i+1); j<n; j++) {
            ll w = abs(coord[i].first - coord[j].first) + 1;
            ll h = abs(coord[i].second - coord[j].second) + 1;
            if(area < w*h) area = w*h;
        }
    }
    cout << area<< endl;
}