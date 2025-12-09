#include<iostream>
#include<string>
#include<vector>
#include <set>
using namespace std;

using ll = long long;

ll count_part1(vector<vector<char>>& grid) {
    ll splits = 0;
    set<int> active;
    for(int i=0; i<grid[0].size(); i++) {
        if(grid[0][i] == 'S') {
            active.insert(i);
            break;
        }
    }

    for(int row=1; row<grid.size(); row++) {
        set<int> active_tmp = {};
        for(int col : active) {
            if(grid[row][col] == '.') active_tmp.insert(col);
            else {
                if(col > 0) active_tmp.insert(col-1);
                if(col < (grid[0].size()-1)) active_tmp.insert(col+1);
                splits++;
            }
        }
        active = active_tmp;
    }
    return splits;
}

ll count_part2(vector<vector<char>>& grid) {
    ll splits = 0;
    set<int> active;
    int cols = grid[0].size();
    vector<ll> ways(cols, 0LL);
    for(int i=0; i<cols; i++) {
        if(grid[0][i] == 'S') {
            active.insert(i);
            ways[i] = 1;
            break;
        }
    }

    for(int row=1; row<grid.size(); row++) {
        set<int> active_tmp = {};
        vector<ll> ways_tmp(cols, 0LL);
        for(int col : active) {
            if(grid[row][col] == '.') {
                active_tmp.insert(col);
                ways_tmp[col] += ways[col];
            }
            else {
                if(col > 0) {
                    active_tmp.insert(col-1);
                    ways_tmp[col - 1] += ways[col];
                }
                if(col < (grid[0].size()-1)) {
                    active_tmp.insert(col+1);
                    ways_tmp[col + 1] += ways[col];
                }
            }
        }
        ways = ways_tmp;
        active = active_tmp;
    }

    for(ll z : ways) splits += z;
    return splits;
}   

int main() {
    vector<vector<char>> grid;
    string s;
    while(getline(cin, s)) {
        if(s.empty()) break;
        vector<char> row;
        for(char c : s) row.push_back(c);
        grid.push_back(row);
    }

    // cout<<count_part1(grid)<<endl;
    cout << count_part2(grid) <<endl;
}