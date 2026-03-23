#include <algorithm>
#include <iostream>
#include <iterator>
#include <string>
#include <vector>

using namespace std;

template<class N> N get_gcd(N a, N b) {
  if (a < b) {
    N t = a;
    a = b;
    b = t;
  }
  while (b != 0) {
    N c = b;
    b = a % b;
    a = c;
  }
  return a;
}

int main() {
  int batch;
  cin >> batch;
  for (int i = 0; i < batch; i++) {
    int a, b, c;
    cin >> a >> b >> c;
    cout << get_gcd(get_gcd(a, b), c) << endl;
  }
}
