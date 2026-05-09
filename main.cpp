#include <algorithm>
#include <iostream>
#include <iterator>
#include <string>
#include <vector>

using namespace std;

int main() {
  int n, p = 1;
  cin >> n;
  while (--n) {
    p = (p + 1) * 2;
  }
  cout << p << endl;
}
