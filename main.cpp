#include <algorithm>
#include <iostream>
#include <iterator>
#include <string>
#include <vector>

using namespace std;

int main() {
  string s, ss;
  auto max_cp = s.begin();
  cin >> s >> ss;
  for (auto i = s.begin() + 1; i < s.end(); ++i) {
    if (*i > *max_cp) {
      max_cp = i;
    }
  }
  s.insert(max_cp - s.begin() + 1, ss);
  cout << s << endl;
}
