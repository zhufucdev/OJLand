#include <algorithm>
#include <iostream>
#include <iterator>
#include <string>
#include <vector>

using namespace std;

int main() {
    long long w, h;
    cin >> w >> h;
    auto rotate = [&]{
        if (h > w) swap(w, h);
    };
    long long area_count = 0;
    while (w > 0 && h > 0) {
        rotate();
        area_count += w / h;
        w %= h;
    }
    cout << area_count << endl;
}
