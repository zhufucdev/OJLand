#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <iterator>
#include <ostream>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

using namespace std;

struct Match {
  int rounds;
  int wins = 0, losses = 0;

public:
  void reset() {
    wins = 0;
    losses = 0;
  }
  bool empty() { return wins == 0 && losses == 0; }
  bool completed() {
    return max(wins, losses) >= rounds && abs(wins - losses) >= 2;
  }
  friend ostream &operator<<(ostream &os, const Match &match) {
    return os << match.wins << ":" << match.losses;
  }
};

int main() {
  char winnership;
  pair<Match, stringstream> matches[] = {make_pair(Match{11}, stringstream{}),
                                         make_pair(Match{21}, stringstream{})};
  while ((winnership = cin.get()) != 'E') {
    switch (winnership) {
    case 'W':
      for (auto &[match, output] : matches) {
        match.wins++;
        if (match.completed()) {
          output << match << endl;
          match.reset();
        }
      }
      break;
    case 'L':
      for (auto &[match, output] : matches) {
        match.losses++;
        if (match.completed()) {
          output << match << endl;
          match.reset();
        }
      }
      break;
    }
  }
  for (auto &[match, output] : matches) {
    if (!match.completed()) {
      output << match << endl;
    }
  }
  for (auto &[match, output] : matches) {
    cout << output.str() << endl;
  }
}
