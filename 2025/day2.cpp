#include <iostream>
#include <string>
#include <sstream>

using namespace std;
using ll = long long;

//PART 1
// bool good(ll x) {
//     string s = to_string(x);
//     if(s.length()%2 == 1) return false;
//     if(s.substr(0, s.length()/2) == s.substr(s.length()/2)) {
//         // cout<<s<<endl;
//         return true;
//     }
//     return false;
// }
//PART 2
bool good(ll x) {
    string s = to_string(x);
    int dig = s.length();
    for(int rep = 2; rep <= dig; rep++) {
        if(s.length()%rep != 0) continue;
        int len = s.length()/rep;
        string subs = s.substr(0, len);
        bool found = true;
        for(int i=1; i<rep && !false; i++) {
            string next_sub = s.substr(len*i, len);
            if(next_sub != subs) found = false;
        }
        if(found) return true;
    }
    return false;
}

int main() {    
    ll count = 0;
    string s;
    getline(cin, s);

    stringstream ss(s);
    string t;
    while(getline(ss, t, ',')) {
        ll a, b;
        char hyphen;
        stringstream st(t);
        if(!(st >> a)) continue;
        if(!(st >> hyphen)) continue;
        if(!(st >> b)) continue;

        for(ll i = a; i <=b; i++) {
            if(good(i)) count+=i;
        }
    }
    cout<<count<<endl;
}