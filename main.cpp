#include <algorithm>
#include <iostream>
#include <iterator>
#include <string>
#include <utility>
#include <vector>

using namespace std;

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int n;
  cin >> n;
  vector<string> strings(n);
  for (int i = 0; i < n; i++)
    cin >> strings[i];

  int best = 0;
  const string &s0 = strings[0];
  int L = s0.size();

  for (int i = 0; i < L; i++) {
    for (int j = i + 1; j <= L; j++) {
      int length = j - i;
      if (length <= best)
        continue;

      string x = s0.substr(i, length);
      string rx = string(x.rbegin(), x.rend());

      bool valid = true;
      for (const string &y : strings) {
        if (y.find(x) == string::npos && y.find(rx) == string::npos) {
          valid = false;
          break;
        }
      }

      if (valid)
        best = length;
    }
  }

  cout << best << "\n";

  return 0;
}
