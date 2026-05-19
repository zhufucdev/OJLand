#include <algorithm>
#include <iomanip>
#include <iostream>
#include <iterator>
#include <string>
#include <vector>

using namespace std;

struct clock {
  int hour, minute;

  clock operator+(const clock &c) const {
    clock r = {hour + c.hour, minute + c.minute};
    if (r.minute >= 60) {
      r.minute -= 60;
      ++r.hour;
    }
    r.hour %= 24;
    return r;
  }

  friend istream &operator>>(istream &is, clock &c) {
    is >> c.hour;
    is.get();
    is >> c.minute;
    return is;
  }

  friend ostream &operator<<(ostream &os, const clock &c) {
    os << setw(2) << setfill('0') << c.hour << ":" << setw(2) << c.minute;
    return os;
  }
};

int main() {
  int n;
  cin >> n;
  for (int i = 0; i < n; ++i) {
    struct clock clk, delta;
    cin >> clk >> delta;
    cout << clk + delta << endl;
  }
}
