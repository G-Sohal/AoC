#include <iostream>
#include <string>
#include <sstream>
#include <vector>
#include <set>

using namespace std;

using ll = long long;

int min_switches_helper(int i, vector<bool>& state, set<int>& lights_on, vector<set<int>>& buttons, int used) {
    // base case i out of bounds
    int count = buttons.size();
    if(i == buttons.size()) {
        bool done = true;
        for(int i=0; i < state.size() && done; i++) {
            if(state[i]) {
                if(!lights_on.count(i)) done = false;
            }
            else if(lights_on.count(i)) done = false;
        }
        if(done) count = min(count, used);
        return count;
    }
    int p1 = min_switches_helper(i+1, state, lights_on, buttons, used);
    for(int j : buttons[i]) state[j] = !state[j];
    int p2 = min_switches_helper(i+1, state, lights_on, buttons, used + 1);
    count = min(count, min(p1, p2));
    for(int j : buttons[i]) state[j] = !state[j];
    return count;
    // if achieved then this is a possible ans and no need to go further 
    // if not then use ahead and check either with or without using this button
}

int min_switches(int total_lights, set<int> lights_on, vector<set<int>> buttons, int i = 0) {
    vector<bool> state(total_lights, false);
    return min_switches_helper(0, state, lights_on, buttons, 0);
}

int main() {    
    string s;
    vector<set<int>> lights;
    vector<int> num_lights;
    vector<vector<set<int>>> tog;
    int num_switches = 0;
    while(getline(cin, s)) {
        if(s.empty()) break;
        stringstream ss(s);
        string t;
        set<int> set_l = {}, set_t = {};
        vector<set<int>> v_set_t;
        while(ss >> t) {
            if(t[0] == '[') {
                for(int i=1; i<(t.length() - 1); i++) if(t[i] == '#') set_l.insert(i-1);
                num_lights.push_back(t.length() - 2);
            }
            else if(t[0] == '(') {
                set_t = {};
                t = t.substr(1, t.length() - 2);
                for(char &c : t) if(c == ',') c = ' ';
                stringstream tss(t);
                int z;
                while(tss >> z) {
                    set_t.insert(z);
                }
                v_set_t.push_back(set_t);
            }
        }
        lights.push_back(set_l);
        tog.push_back(v_set_t);
        num_switches++;
    }
    ll count = 0;
    for(int i=0; i<num_switches; i++) {
        int z = min_switches(num_lights[i], lights[i], tog[i], i);
        // cout << z << endl;
        count += z;
    }
    cout << count << endl;
}