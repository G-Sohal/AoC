#include <iostream>
#include <string>
#include <sstream>
#include <set>

using namespace std;
using ll = unsigned long long;

int main() {
    // PART 1
    // set<pair<ll, ll>> ranges;
    // string s;
    // while(getline(cin, s)) {
    //     if(s.empty()) break;
    //     auto hyphen = s.find('-');
    //     ll x = stoll(s.substr(0, hyphen));
    //     ll y = stoll(s.substr(hyphen+1));
    //     ranges.insert({x, y});
    // }
    
    // ll count = 0;
    // while(getline(cin, s)) {
    //     ll x = stoll(s);
    //     for(auto p : ranges) {
    //         if((x >= p.first) && (x <= p.second)) {
    //             count += 1; 
    //             break;
    //         }
    //     }
    // }
    // cout << count << endl;

    // PART 2
    // 2 mistakes: multiset (not set) and overcounting if [x, x] type range given
    multiset<pair<ll, int>> ranges; // -1 entry +1 exit
    string s;
    while(getline(cin, s)) {
        if(s.empty()) break;
        auto hyphen = s.find('-');
        ll x = stoll(s.substr(0, hyphen));
        ll y = stoll(s.substr(hyphen+1));
        ranges.insert({x, -1});
        ranges.insert({y, 1});
    }
    ll count = 0;
    ll tmp = 0;
    ll y = 0;
    ll prev = 0;
    bool flag = true;
    for(auto p : ranges) {
        tmp += p.second;
        if(tmp == -1 && flag && prev != p.first) {
            y = p.first;
            flag = false;
        }
        else if(tmp == 0) {
            count += (p.first - y) + 1;
            flag = true;
            prev = p.first;
        }
    }
    cout << count << endl;  
}