#include <algorithm>
#include <functional>
#include <iostream>
#include <iterator>
#include <queue>
#include <string>
#include <vector>

using namespace std;

int main() {
  long n, t;
  cin >> n >> t;
  priority_queue<long, vector<long>, std::greater<long>> tiger_hps;
  for (auto i = 0; i < n; ++i) {
    long hp;
    cin >> hp;
    tiger_hps.emplace(hp);
  }
  while (!tiger_hps.empty() && t >= tiger_hps.top()) {
    t -= tiger_hps.top();
    tiger_hps.pop();
  }
  cout << n - tiger_hps.size() << endl;
}
