#include <algorithm>
#include <iostream>
#include <iterator>
#include <string>
#include <vector>

using namespace std;

template <typename M> M solve(const M a, const M b, const M mod) {
  M sum = 0;
  for (int i = 1; i <= a; ++i) {
    const M modular = i % mod;
    M t = modular;
    for (int j = 1; j < b; ++j) {
      t *= modular;
      t %= mod;
    }
    sum += t;
  }
  sum %= mod;
  return sum;
}

int main() {
  int a, b;
  cin >> a >> b;
  cout << solve(a, b, 10000) << endl;
}
