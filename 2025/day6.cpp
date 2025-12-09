#include <algorithm>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

using ll = long long;

int main() {
    vector<string> v;
    string s;
    while(getline(cin, s)) {
        if(s.empty()) break;
        v.push_back(s);
    }
    
    string ops = v.back(); v.pop_back();
    vector<stringstream> rows_ss(v.size());
    for(int i=0; i<rows_ss.size(); i++) rows_ss[i].str(v[i]);

    vector<int> len;
    for(int i=0; i<rows_ss.size(); i++) {
        int j = 0;
        while(rows_ss[i] >> s) {
            if(s.empty()) break;
            if(i == 0) len.push_back(s.length());
            else if(len[j] < s.length()) len[j] = s.length();
            j++;
        }
    }
    // for(int l : len) cout<<l<<" ";
    // cout<<endl;

    stringstream op_ss(ops);
    char op;
    ll ans = 0LL;
    int cols = len.size();
    int col = 0;
    vector<ll> start(cols, 0), end(cols, len[0]);
    for(int i=1; i<cols; i++) {
        start[i] = start[i-1] + len[i - 1] + 1;
        end[i] = end[i-1] + len[i] + 1;
    }

    while(op_ss >> op) {
        vector<ll> nums;
        ll val;
        int iter = len[col];
        for(int j=0; j<iter; j++) {
            string tmp = "";
            for(int i=0; i<v.size(); i++) {
                char c = v[i][start[col] + j];
                if(c == ' ') continue;
                else tmp = tmp + c;
            }
            if(!tmp.empty())nums.push_back(stoll(tmp));
        }
        // for(ll num : nums) cout << num <<" ";
        // cout<<endl;
        ll res;
        if(op == '+') {
            res = 0LL;
            for(ll z : nums) res += z;
        }
        else {
            res = 1;
            for(ll z : nums) res *= z;
        }
        ans += res;
        col++;
    }
    cout<<ans<<endl;
    // v.pop_back(); // op wali line

    // ll ans = 0LL;
    // for(int i=0; i<op.size(); i++) {
    //     ll res;

    //     vector<string> extr;
    //     int len = v[0][i].length();
    //     for(int k = 0; k<len; k++) {
    //         string tmp = "";
    //         for(int j=0; j<v.size(); j++) {
    //             char z = v[j][i][k];
    //             if(z == ' ') break;
    //             else tmp = tmp + z;
    //         }
    //         extr.push_back(tmp);
    //     }
    //     for(string z : extr) cout<<z<<" ";

    //     cout<<endl;
    //     if(op[i] == "+") {
    //         res = 0LL;
    //         for(int j=0; j<extr.size(); j++) res+=stoll(extr[j]);
    //     }
    //     else {
    //         res = 1;
    //         for(int j=0; j<extr.size(); j++) res*=stoll(extr[j]);
    //     }
    //     ans += res;
    // }
    // cout<<ans<<endl;
}