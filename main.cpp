#include <algorithm>
#include <iostream>
#include <iterator>
#include <string>
#include <vector>

using namespace std;

int stoi_radix(const string &s, int radix) {
  int res = 0;
  for (char c : s) {
    int v;
    if (isdigit(c))
      v = c - '0';
    else if (islower(c))
      v = c - 'a' + 10;
    else
      v = c - 'A' + 10;
    if (v >= radix)
      return -1;
    res = res * radix + v;
  }
  return res;
}

int find_radix(const vector<string> &tokens, int starter_radix = 2) {
  for (int radix = starter_radix; radix <= 16; radix++) {
    auto a = stoi_radix(tokens[0], radix), b = stoi_radix(tokens[1], radix),
         c = stoi_radix(tokens[2], radix);
    if (a == -1 || b == -1 || c == -1)
      continue;
    if (a * b == c) {
      return radix;
    }
  }
  return 0;
}

int main() {
  int n;
  cin >> n;
  cin.ignore();
  while (n--) {
    string line;
    getline(cin, line);
    vector<string> tokens;
    auto pos = 0, starter_radix = 2;
    while ((pos = line.find(' ', 0)) != string::npos) {
      tokens.push_back(line.substr(0, pos));
      for (const auto &c : tokens.back()) {
        if (isdigit(c)) {
          auto v = c - '0';
          starter_radix = max(starter_radix, v + 1);
        }
      }
      line.erase(0, pos + 1);
    }
    tokens.push_back(line);
    cout << find_radix(tokens, starter_radix) << endl;
  }
}
