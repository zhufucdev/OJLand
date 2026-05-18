#include <algorithm>
#include <functional>
#include <iostream>
#include <iterator>
#include <queue>
#include <string>
#include <vector>

using namespace std;
template <typename T> struct range {
  T start, end;

  bool operator==(const range &b) { return start == b.start && end == b.end; }
  bool operator!=(const range &b) { return !(*this == b); }
};

template <typename T, typename comp> struct range_start {
  comp inner;
  bool operator()(const range<T> &a, const range<T> &b) const {
    return inner(a.start, b.start);
  }
};

int main() {
  priority_queue<range<int>, vector<range<int>>, range_start<int, greater<>>>
      pq;
  int n;
  cin >> n;
  for (int i = 0; i < n; ++i) {
    range<int> r;
    cin >> r.start >> r.end;
    pq.push(r);
  }
  vector<range<int>> result;
  auto merging = pq.top();
  pq.pop();
  while (!pq.empty()) {
    auto top = pq.top();
    pq.pop();
    if (top.start != merging.start) {
      if (top.end <= merging.end) {
        continue;
      }
      if (merging.end <= top.start) {
        result.emplace_back(merging);
        merging = top;
      } else {
        merging.end = top.end;
      }
    } else {
      if (top.end <= merging.end) {
        continue;
      }
      merging.end = top.end;
    }
  }
  if (result.empty() || *result.end() != merging) {
    result.emplace_back(merging);
  }
  for (auto &r : result) {
    cout << r.start << " " << r.end << endl;
  }
}
