#include <algorithm>
#include <cmath>
#include <iostream>
#include <iterator>
#include <string>
#include <vector>

using namespace std;

template <typename T> T get_min_decomposition(T n, T m) {
  auto sqrt_n = sqrt(n);
  for (int decompound = 1; decompound <= sqrt_n; ++decompound) {
    auto decompound2 = m - decompound;
    if (n / decompound * decompound == n &&
        n / decompound2 * decompound2 == n) {
      return decompound;
    }
  }
  return -1;
}

int main() {
  int n;
  cin >> n;
  for (int i = 0; i < n; ++i) {
    int n, m;
    cin >> n >> m;
    cout << get_min_decomposition(n, m) << endl;
  }
}
