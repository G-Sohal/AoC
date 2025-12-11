#include<iostream>
#include<string>
#include<sstream>
#include<vector>

using namespace std;

using ll = long long;

vector<pair<int, int>> coord;
int n = 0;
bool valid(int i, int j) {
    int x1 = min(coord[i].first, coord[j].first);
    int x2 = max(coord[i].first, coord[j].first);
    int y1 = min(coord[i].second, coord[j].second);
    int y2 = max(coord[i].second, coord[j].second);

    double cx = (double)(x1 + x2)/2.0, cy = (double)(y1 + y2)/2.0;
    bool interior = false;
    for(int k=0; k<coord.size(); k++) {
        int px = coord[k].first; 
        int py = coord[k].second;
        int qx = coord[(k + 1) % n].first;
        int qy = coord[(k + 1) % n].second;
        if((px > cx) != (qx > cx)) {
            double ci = (double)(qy - py)*(cx - qx) / (qx - px) + qy;
            if(cy < ci) interior = !interior;
        }
        px = qx; py = qy;
    }
    if(!interior) return false;

    for(int k=0; k<coord.size(); k++) {
        int px = coord[k].first;
        int py = coord[k].second;
        int qx = coord[(k + 1) % n].first;
        int qy = coord[(k + 1) % n].second;
        if(qx == px) {
            if((x1 < px) && (x2 > px) && !((py <= y1) && (qy <= y1)) && !((py >= y2) && (qy >= y2))) return false;
        }
        else {
            if((y1 < py) && (y2 > py) && !((px <= x1) && (qx <= x1)) && !((px >= x2) && (qx >= x2))) return false;
        }
        px = qx; py = qy;
    }
    
    return true;
}

int main() {
    string s;
    // ll W = 0, H = 0;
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
        // W = max(x, W);
        // H = max(y, H);
        n++;
    }
    // PART 1 M1
    // ll area = 0LL;
    // for(int i=0; i<n; i++) {
    //     for(int j=(i+1); j<n; j++) {
    //         ll w = abs(coord[i].first - coord[j].first) + 1;
    //         ll h = abs(coord[i].second - coord[j].second) + 1;
    //         if(area < w*h) area = w*h;
    //     }
    // }
    // cout << area<< endl;
    // PART 1 M1 (convex hull (padh ke fir iss m naal implement karn da try karde hain tho n inna vadda nhi h))

    // PART 2
    ll area = 0LL;
    for(int i=0; i<n; i++) {
        for(int j=(i+1); j<n; j++) {
            ll w = abs(coord[i].first - coord[j].first) + 1;
            ll h = abs(coord[i].second - coord[j].second) + 1;
            if(area > w*h) continue;
            else if(valid(i, j)) area = w*h;
        }
    }
    cout << area << endl;
}