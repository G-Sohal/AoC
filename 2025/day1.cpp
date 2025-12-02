#include<iostream>
#include<string>
using namespace std;

using ll = long long;

int main() {
    ll count = 0;
    int i = 50;
    string s;
    // PART 1
    // while(cin >> s) {
    //     char direction = s[0];
    //     int value = stoi(s.substr(1));
    //     int l = i;
    //     if(direction == 'L') {
    //         i -= value;
    //     }
    //     else {
    //         i += value;
    //     }
    //     i%=100;
    //     if(i == 0) count++;
    // }
    // cout<<count<<endl;

    // PART 2
    while(cin >> s) {
        char direction = s[0];
        int value = stoi(s.substr(1));
        int l = i;
        if(direction == 'L') {
            i -= value;
            for(int j = l - 1; j >= i; j--) {
                if(j % 100 == 0) {
                    count++;
                }
            }
        }
        else {
            i += value;
            for(int j = l + 1; j <= i; j++) {
                if(j % 100 == 0) {
                    count++;
                }
            }
        }
    }
    cout<<count<<endl;
}