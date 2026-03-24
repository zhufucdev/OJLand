#include <algorithm>
#include <iostream>
#include <iterator>
#include <string>
#include <vector>

using namespace std;

int main() {
  int k;
  string s, t;
  cin >> k >> s;
  for (int i = 0; i < s.length(); ++i) {
    t.push_back(s[(i + k) % s.length()]);
  }
  cout << t << endl;
}
