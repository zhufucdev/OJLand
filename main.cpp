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

void print_intarray(const vector<char> &intarr) {
  auto filter_zero = true;
  for (auto i = intarr.rbegin(); i != intarr.rend(); ++i) {
    if (filter_zero && *i == 0) {
      continue;
    }
    cout << (int)*i;
    filter_zero = false;
  }
  if (filter_zero) {
    cout << "0";
  }
}

vector<char> get_op(const vector<char> &intarr) {
  vector<char> r(intarr);
  auto borrow = 0;
  for (auto i = 0; i < r.size(); ++i) {
    r[i] -= borrow;
    if (r[i] <= 0) {
      r[i] += 10;
      borrow = 1;
    } else {
      borrow = 0;
    }
  }
  if (borrow > 0) {
    r[r.size() - 1] = 0;
  }
  return r;
}

vector<char> intarray_minus(const vector<char> &a, const vector<char> &b) {
  vector<char> r(max(a.size(), b.size()) + 1);
  auto borrow = 0;
  for (auto i = 0; i < r.size(); ++i) {
    auto t = (i < a.size() ? a[i] : 0) - (i < b.size() ? b[i] : 0) - borrow;
    if (t < 0) {
      r[i] = t + 10;
      borrow = 1;
    } else {
      r[i] = t;
      borrow = 0;
    }
  }
  return r;
}

int main() {
  string a, b;
  cin >> a >> b;
  auto result = intarray_minus(to_intarray(a), get_op(to_intarray(b)));
  print_intarray(result);
  cout << endl;
}
