#include <algorithm>
#include <cmath>
#include <cstddef>
#include <iostream>
#include <iterator>
#include <string>
#include <vector>

using namespace std;

template <typename T> T count_combinations(T lilypads) {
  if (lilypads <= 2) {
    return lilypads;
  }
  return count_combinations(lilypads - 1) + count_combinations(lilypads - 2);
}

int main() {
  int n;
  cin >> n;
  cout << count_combinations(n) << endl;
}
