#include <algorithm>
#include <cstddef>
#include <iomanip>
#include <iostream>
#include <iterator>
#include <map>
#include <string>
#include <vector>

using namespace std;

auto off_by_tz = map<string, char>{
    {"UTC", 0},      {"GMT", 0},   {"BST", 1},    {"IST", 1},    {"WET", 0},
    {"WEST", 1},     {"CET", 1},   {"CEST", +2},  {"EET", +2},   {"EEST", +3},
    {"MSK", +3},     {"MSD", +4},  {"AST", -4},   {"ADT", -3},   {"NST", -3.5},
    {"NDT", -2.5},   {"EST", -5},  {"EDT", -4},   {"CST", -6},   {"CDT", -5},
    {"MST", -7},     {"MDT", -6},  {"PST", -8},   {"PDT", -7},   {"HST", -10},
    {"AKST", -9},    {"AKDT", -8}, {"AEST", +10}, {"AEDT", +11}, {"ACST", +9.5},
    {"ACDT", +10.5}, {"AWST", +8},
};

struct time_struct {
  int hour;
  int minute;

  friend ostream &operator<<(ostream &os, const time_struct &ts) {
    if (ts.hour == 12 && ts.minute == 0) {
      return os << "noon";
    } else if (ts.hour == 0 && ts.minute == 0) {
      return os << "midnight";
    } else if (ts.hour > 12) {
      return os << ts.hour - 12 << ":" << ts.minute << " p.m.";
    } else {
      return os << (ts.hour == 0 ? 12 : ts.hour) << ":" << ts.minute << " a.m.";
    }
  }
};

struct time_conv {
  time_struct ts;
  string tz_src;
  string tz_dst;

  friend istream &operator>>(istream &is, time_conv &tc) {
    string line;
    while (is.peek() == '\n' || is.peek() == '\r' || is.peek() == ' ') {
      is.ignore();
    }
    std::getline(is, line);

    vector<string> tokens;
    tokens.reserve(4);
    auto sep = line.find(' ');
    while (sep != string::npos) {
      tokens.push_back(line.substr(0, sep));
      line.erase(0, sep + 1);
      sep = line.find(' ');
    }
    tokens.push_back(line);

    size_t col;
    switch (tokens.size()) {
    case 3:
      if (tokens[0] == "midnight") {
        tc.ts.hour = 0;
      } else if (tokens[0] == "noon") {
        tc.ts.hour = 12;
      } else {
        throw runtime_error("invalid time");
      }
      tc.ts.minute = 0;
      tc.tz_src = tokens[1];
      tc.tz_dst = tokens[2];
      break;

    case 4:
      col = tokens[0].find(':');
      tc.ts.hour = stoi(tokens[0].substr(0, col));
      tc.ts.minute = stoi(tokens[0].substr(col + 1));
      if (tokens[1] == "p.m." && tc.ts.hour != 12) {
        tc.ts.hour += 12;
      }
      tc.tz_src = tokens[2];
      tc.tz_dst = tokens[3];
      break;

    default:
      throw runtime_error("invalid tokens");
    }
    return is;
  }

  time_struct get_converted_time() {
    auto ts = this->ts;
    ts.hour -= off_by_tz[this->tz_src];
    ts.hour += off_by_tz[this->tz_dst];
    while (ts.hour < 0)
      ts.hour += 24;
    ts.hour %= 24;
    return ts;
  }
};

int main() {
  int n;
  cin >> n;
  for (int i = 0; i < n; ++i) {
    time_conv tc;
    cin >> tc;
    cout << tc.get_converted_time() << endl;
  }
  return 0;
}
