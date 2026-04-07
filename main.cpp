#include <algorithm>
#include <iostream>
#include <iterator>
#include <string>
#include <vector>

using namespace std;

void intarray_plus(vector<char> &a, const vector<char> &b) {
  vector<char> r(500);
  auto carry = 0;
  for (auto i = 0; i < r.size(); ++i) {
    auto t = a[i] + b[i] + carry;
    if (t > 9) {
      r[i] = t - 10;
      carry = 1;
    } else {
      r[i] = t;
      carry = 0;
    }
  }
  for (auto i = 0; i < r.size(); ++i) {
    a[i] = r[i];
  }
}

void times_two(vector<char> &a) { return intarray_plus(a, a); }

int main() {
  int n;
  cin >> n;
  auto current = vector<char>(500, 0);
  current[0] = 1;
  auto sum = vector<char>(500, 0);
  for (int i = 0; i < n; i++) {
    intarray_plus(sum, current);
    times_two(current);
  }
  for (auto c = sum.rbegin(); c != sum.rend(); ++c) {
    cout << (char)('0' + *c);
  }
  cout << endl;
}
