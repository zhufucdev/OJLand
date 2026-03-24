#include <algorithm>
#include <iostream>
#include <iterator>
#include <string>
#include <vector>

using namespace std;

char to_hex(unsigned char c) {
  if (c < 10) {
    return c + '0';
  }
  return c - 10 + 'A';
}

int main() {
  string n;
  cin >> n;
  unsigned char buf = 0;
  string s;
  for (auto i = n.rbegin(); i != n.rend(); ++i) {
    buf |= (*i - '0') << (i - n.rbegin()) % 4;
    if ((i - n.rbegin() + 1) % 4 == 0) {
      // flush
      string digit = {to_hex(buf)};
      s.insert(0, digit);
      buf = 0;
    }
  }
  if (n.length() % 4 != 0) {
    s.insert(0, {to_hex(buf)});
  }
  cout << s << endl;
}
