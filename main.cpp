#include <algorithm>
#include <iostream>
#include <iterator>
#include <string>
#include <vector>

using namespace std;

vector<char> to_intarray(string &s) {
  vector<char> v;
  transform(s.rbegin(), s.rend(), back_inserter(v),
            [](auto c) { return c - '0'; });
  return v;
}

vector<char> intarray_plus(const vector<char> &a, const vector<char> &b) {
  vector<char> r(max(a.size(), b.size()) + 1);
  auto carry = 0;
  for (auto i = 0; i < r.size(); ++i) {
    auto t = (i < a.size() ? a[i] : 0) + (i < b.size() ? b[i] : 0) + carry;
    if (t > 9) {
      r[i] = t - 10;
      carry = 1;
    } else {
      r[i] = t;
      carry = 0;
    }
  }
  return r;
}

int main() {
  string a, b;
  cin >> a >> b;
  auto result = intarray_plus(to_intarray(a), to_intarray(b));
  auto filter_zero = true;
  for (auto i = result.rbegin(); i != result.rend(); ++i) {
    if (filter_zero && *i == 0) {
      continue;
    }
    cout << (int)*i;
    filter_zero = false;
  }
  cout << endl;
}
