#include <algorithm>
#include <functional>
#include <iostream>
#include <iterator>
#include <queue>
#include <string>
#include <vector>

using namespace std;

int main() {
  struct less_or_shorter {
    bool operator()(const string &a, const string &b) const {
      return a + b < b + a;
    }
  };
  priority_queue<string, std::vector<string>, less_or_shorter> pq;
  int n;
  cin >> n;
  for (int i = 0; i < n; ++i) {
    string s;
    cin >> s;
    pq.push(s);
  }
  while (!pq.empty()) {
    cout << pq.top();
    pq.pop();
  }
  cout << endl;
}
