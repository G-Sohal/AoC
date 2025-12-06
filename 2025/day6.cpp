#include<iostream>
#include <sstream>
#include<string>
#include <vector>

using namespace std;

using ll = long long;

int main() {
    string s;
    vector<vector<string>> v;
    vector<string> op;
    
    while(getline(cin, s)) {\
        if (s.empty()) break;
        stringstream ss(s);
        vector<string> row;
        string t;
        while(ss >> t) {
            if(t == "+" || t == "*") {
                op.push_back(t);
            }
            else {
                row.push_back(t);
            }
        }
        if(!row.empty()) v.push_back(row);
    }
    ll ans = 0LL;
    for(int i=0; i<op.size(); i++) {
        ll res;
        vector<string> extr;
        vector<int> ind(v.size());
        int iter = 0;
        for(int j=0; j<v.size(); j++) {
            ind[j] = v[j][i].length() - 1; 
            iter = max(iter, ind[j]+1);
        }
        while(iter--) {
            string tmp = "";
            for(int j=0; j<v.size(); j++) {
                if(ind[j] >= 0) tmp += v[j][i][ind[j]];
                ind[j]--;
            }
            extr.push_back(tmp);
        }
        for(string z : extr) cout<<z<<" ";
        cout<<endl;
        if(op[i] == "+") {
            res = 0LL;
            for(int j=0; j<extr.size(); j++) res+=stoll(extr[j]);
        }
        else {
            res = 1;
            for(int j=0; j<extr.size(); j++) res*=stoll(extr[j]);
        }
        ans += res;
    }
    cout<<ans<<endl;
}