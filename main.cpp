#include <algorithm>
#include <functional>
#include <iostream>
#include <iterator>
#include <queue>
#include <string>
#include <vector>

using namespace std;
struct signup {
  int order, members;
  string name, continent;

  friend ostream &operator<<(ostream &os, const signup &s) {
    os << s.order << " " << s.name << " " << s.members << " "
         << s.continent;
    return os;
  }
};

template <typename comp> struct signup_name {
  comp inner;
  bool operator()(const signup &a, const signup &b) const {
    return inner(a.name, b.name);
  }

};

int main() {
  priority_queue<signup, vector<signup>, signup_name<greater<>>> pq;
  int n;
  cin >> n;
  signup host;
  for (int i = 0; i < n; ++i) {
    signup r;
    cin >> r.order >> r.name >> r.members >> r.continent;
    if (r.name == "China") {
      host = r;
    } else {
      pq.push(r);
    }
  }
  while (!pq.empty()) {
    auto top = pq.top();
    cout << top << endl;
    pq.pop();
  }
  cout << host << endl;
}

/*
5
1 France 123 Europe
2 Russia 254 Europe
3 Japan 235 Asia
4 Germany 185 Europe
5 China 560 Asia
*/
