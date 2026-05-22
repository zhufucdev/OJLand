#include <algorithm>
#include <functional>
#include <iostream>
#include <iterator>
#include <list>
#include <queue>
#include <string>
#include <vector>

using namespace std;

int main() {
  vector<list<int>> lines;
  int lines_count = 0;
  cin >> lines_count;
  for (int i = 0; i < lines_count; ++i) {
    int line_length = 0;
    cin >> line_length;
    lines.emplace_back(line_length);
  }
  for (auto &line : lines) {
    for (auto &item : line) {
      cin >> item;
    }
  }
  int bad_people_count;
  cin >> bad_people_count;
  for (int i = 0; i < bad_people_count; ++i) {
    int id, line_no;
    cin >> id >> line_no;
    lines[line_no - 1].insert(lines[line_no - 1].begin(), id);
  }
  for (auto &line : lines) {
    auto iter = line.begin();
    for (int i = 0; i < line.size(); ++i) {
      cout << *iter++;
      if (i < line.size() - 1) {
        cout << " ";
      }
    }
    cout << endl;
  }
}
