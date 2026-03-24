#include <algorithm>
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

template <typename T> T reversed(T n) {
  T r = 0;
  while (n > 0) {
    r *= 10;
    r += n % 10;
    n /= 10;
  }
  return r;
}

int main() {
  int n;
  cin >> n;
  for (auto i = 0; i < n; i++) {
    int k;
    cin >> k;
    if (is_prime(k) && is_prime(reversed(k))) {
      cout << 1 << endl;
    } else {
      cout << 0 << endl;
    }
  }
}
