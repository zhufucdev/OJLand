#include <algorithm>
#include <cmath>
#include <cstddef>
#include <iostream>
#include <iterator>
#include <string>
#include <vector>

using namespace std;

size_t depth = 0;
void format() {
  for (int i = 0; i < depth; ++i) {
    cout << "\t";
  }
}

size_t count_combinations(const vector<vector<int> *> &groups, int min,
                          int max) {
#if DEBUG
  format();
  cout << "groups[" << min << ", " << max << "]: ";
  for (auto group : groups) {
    for (auto item : *group) {
      cout << item << " ";
    }
    cout << "; ";
  }
  cout << endl;
#endif

  if (groups.empty()) {
#if DEBUG
    format();
    cout << "combs: " << 1 << endl;
#endif
    return 1;
  }
  int combs = 0;
  for (auto item_price : *groups[groups.size() - 1]) {
#if DEBUG
    format();
    cout << "picking " << item_price << endl;
#endif
    if (item_price <= max && (item_price >= min || groups.size() > 1)) {
      auto g = groups;
      g.pop_back();
      depth++;
      combs += count_combinations(g, min - item_price, max - item_price);
      depth--;
    }
  }
#if DEBUG
  format();
  cout << "combs: " << combs << endl;
#endif
  return combs;
}

int main() {
  int min, max;
  vector<int> group_sizes(5);
  for (int i = 0; i < group_sizes.size(); ++i) {
    cin >> group_sizes[i];
  }
  vector<vector<int> *> groups(group_sizes.size());
  for (auto group = groups.begin(); group != groups.end(); ++group) {
    *group = new vector<int>(group_sizes[group - groups.begin()]);
    for (auto item = (*group)->begin(); item != (*group)->end(); ++item) {
      cin >> *item;
    }
  }
  cin >> min >> max;
  cout << count_combinations({groups[0], groups[1], groups[3], groups[4]}, min,
                             max) +
              count_combinations({groups[0], groups[1], groups[3], groups[4],
                                  groups[3], groups[4]},
                                 min, max) +
              count_combinations({groups[2], groups[3], groups[4]}, min, max) +
              count_combinations(
                  {groups[2], groups[3], groups[4], groups[3], groups[4]}, min,
                  max)
       << endl;
}
