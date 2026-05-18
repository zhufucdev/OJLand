#include <algorithm>
#include <cmath>
#include <cstddef>
#include <iostream>
#include <iterator>
#include <string>
#include <vector>

using namespace std;

template <typename T> T count_combinations(T plats, T apples, T maxium_apples) {
  if (plats <= 0 || apples < 0) {
    return 0;
  }
  if (apples == 0 || plats == 1) {
    return 1;
  }
  auto avg = apples * 1.0 / plats;
  auto minium = static_cast<T>(ceil(avg));
  size_t combs = 0;
  for (auto i = minium; i <= maxium_apples; ++i) {
    combs += count_combinations(plats - 1, apples - i, min(i, apples - i));
  }
  return combs;
}

int main() {
  int m, n;
  cin >> m >> n;
  cout << count_combinations(n, m, m) << endl;
}
