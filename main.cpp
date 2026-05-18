#include <algorithm>
#include <functional>
#include <iostream>
#include <iterator>
#include <limits>
#include <queue>
#include <string>
#include <vector>

using namespace std;

int main() {
  int l, n;
  cin >> l >> n;
  float midpoint = l / 2.0f;
  int nearest = std::numeric_limits<int>::max(), farthest = 0;
  for (auto i = 0; i < n; ++i) {
    int x;
    cin >> x;
    int dis = x > midpoint ? l - x : x;
    if (dis < nearest) {
      nearest = dis;
    }
    if (dis > farthest) {
      farthest = dis;
    }
  }
  cout << farthest << ' ' << l - nearest << endl;
}
