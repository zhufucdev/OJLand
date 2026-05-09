#include <algorithm>
#include <iostream>
#include <iterator>
#include <string>
#include <vector>

using namespace std;

string to_radix(int n, int radix) {
  string s;
  while (n) {
    s.push_back(to_string(n % radix)[0]);
    n /= radix;
  }
  reverse(s.begin(), s.end());
  return s;
}

int main() {
  int n ;
  cin >> n;
  for (int i = 0; i < n; i++) {
    int num;
    cin >> num;
    cout << to_radix(num, 6) << endl;
  }
  return 0;
}
