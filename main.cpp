#include <algorithm>
#include <iostream>
#include <iterator>
#include <stdexcept>
#include <string>
#include <vector>

using namespace std;

int main() {
  int n;
  cin >> n;
  vector<string> names;
  for (int i = 0; i < n; ++i) {
    string name;
    cin >> name;
    names.emplace_back(name);
  }
  int w, s;
  [&] {
    string line;
    cin >> line;
    auto sep = find(line.begin(), line.end(), ',');
    if (sep == line.end()) {
      throw std::runtime_error("invalid input");
    }
    w = stoi(string(line.begin(), sep));
    s = stoi(string(sep + 1, line.end()));
  }();

  w--;
  while (!names.empty()) {
    w += s - 1;
    w %= names.size();
    cout << names[w] << endl;
    names.erase(names.begin() + w);
  }
  return 0;
}
