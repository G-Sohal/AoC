#include <iostream>
using namespace std;

using ll = long long;

pair<char, int> value(string s, int j, int k) {
    char val = '0';
    int l = j;
    for(int i=j; i<(s.length() - k); i++) {
        if(s[i] > val) {
            l = i;
            val = s[i];
        }
    }
    return {val, l};
}

int main() {
    // PART 1
    // ll total_joltage = 0;
    // string s;
    // while(cin>>s) {
    //     int dig = s.length();
    //     int i = 0;
    //     char val = '0';
    //     for(int j=0; j < (dig-1); j++) {
    //         if(s[j] > val) {
    //             val = s[j];
    //             i = j;
    //         }
    //     }
    //     char val2 = '0';
    //     for(int j = (i+1); j<dig; j++) {
    //         if(s[j] > val2) {
    //             val2 = s[j];
    //         }
    //     }
    //     total_joltage += 10*(val - '0') + (val2 - '0');
    // }
    // cout << total_joltage;
    // PART 2
    ll total_joltage = 0;
    string s;
    while(cin>>s) {
        int dig = s.length();
        int j = 0;
        ll joltage = 0;
        for(int i=11; i>=0; i--) {
            auto p = value(s, j, i);
            j = p.second + 1;
            joltage *= 10;
            joltage += (p.first - '0');
        }
        total_joltage += joltage;
    }
    cout << total_joltage;
}