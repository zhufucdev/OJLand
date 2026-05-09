#include <algorithm>
#include <cmath>
#include <iostream>
#include <iterator>
#include <string>
#include <vector>

using namespace std;

template <typename T> bool is_prime(T n) {
  if (n < 2)
    return false;
  for (T i = 2; i * i <= n; i++) {
    if (n % i == 0)
      return false;
  }
  return true;
}

int main() {
  int n;
  cin >> n;
  auto sqrt_n = sqrt(n);
  for (int i = 2; i <= sqrt_n; ++i) {
    int decompound = n / i;
    if (decompound * i == n && is_prime(i) && is_prime(decompound)) {
      cout << "Yes" << endl;
      return 0;
    }
  }
  cout << "No" << endl;
}
