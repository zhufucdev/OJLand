#include <algorithm>
#include <iostream>
#include <iterator>
#include <string>
#include <vector>

using namespace std;

int n_solutions(int n) {
  switch (n) {
  case 0:
  case 1:
  case 2:
    return n;
  default:
    return n_solutions(n - 1) + n_solutions(n - 2);
  }
}

int main() {
  int n;
  cin >> n;
  cout << n_solutions(n) << endl;
}
