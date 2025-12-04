#include <iostream>
#include <vector>
#include <string>
using namespace std;
using ll = long long;

// PART 1 + 2
ll count(vector<string>& grid, ll& iter) {
    ll cnt = 0;
    int r = grid.size();
    int c = grid[0].length();
    ll iter_tmp = 0;
    for(int i=0; i<r; i++) {
        for(int j=0; j<c; j++) {
            if(grid[i][j] != '@') continue;
            int tmp = 0;

            if(i>0) {
                if(grid[i-1][j] == '@') tmp++;
                if(j>0 && grid[i-1][j-1] == '@') tmp++;
                if(j < (c-1) && grid[i-1][j+1] == '@') tmp++; 
            }
            if(j > 0 && grid[i][j-1] == '@') tmp++;
            if(j < (c-1) && grid[i][j+1] == '@') tmp++;
            if(i < (c-1)) {
                if(grid[i+1][j] == '@') tmp++;
                if(j>0 && grid[i+1][j-1]=='@') tmp++;
                if(j < (c-1) && grid[i+1][j+1] == '@') tmp++; 
            }

            if(tmp < 4) {
                cnt++;
                grid[i][j] = 'x';
            }
            else iter_tmp++;
        }
    }
    iter = iter_tmp;
    return cnt;
}
int main() {
    vector<string> grid;
    string s;
    ll iter = 0;
    while(cin >> s) {
        grid.push_back(s);
        for(char c: s) {
            if(c == '@') iter++;
        }
    }
    ll total_count = 0;
    ll iter_prev = iter;
    while(iter) {
        total_count += count(grid, iter);
        if(iter_prev == iter) break;
        iter_prev = iter;
    }
    cout << total_count << endl;
}