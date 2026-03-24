#include <algorithm>
#include <iomanip>
#include <iostream>
#include <iterator>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

using namespace std;

class ISBN {
public:
  ISBN() : segs(3), checksum('0') {}

  ISBN(const string &s) : ISBN() { parse_str(std::move(s)); }

  ISBN(const vector<int> segs) : ISBN() {
    if (segs.size() != 3) {
      throw invalid_argument("invalid ISBN segs, size != 3");
    }
    for (auto i = 0; i < 3; ++i) {
      this->segs[i] = segs[i];
    }
    checksum = calc_checksum();
  }

  char calc_checksum() {
    long segs = 0;
    for (auto i = 0; i < 3; ++i) {
      int t = this->segs[i];
      segs += t;
      switch (i) {
      case 0:
        segs *= 1000;
        break;
      case 1:
        segs *= 100000;
        break;
      default:
        break;
      }
    }
    int sum = 0;
    for (auto i = 0; i < 9; ++i) {
      sum += segs % 10 * (9 - i);
      segs /= 10;
    }
    auto checksum = sum % 11;
    return checksum > 9 ? 'X' : ('0' + checksum);
  }

  bool is_valid() { return this->calc_checksum() == this->checksum; }

  friend ostream &operator<<(ostream &os, const ISBN &isbn) {
    return cout << isbn.segs[0] << "-" << setw(3) << setfill('0')
                << isbn.segs[1] << "-" << setw(5) << isbn.segs[2] << "-"
                << isbn.checksum;
  }

  friend istream &operator>>(istream &is, ISBN &isbn) {
    string buf;
    cin >> buf;
    isbn.parse_str(buf);
    return is;
  }

  vector<int> get_segs() { return this->segs; }

private:
  vector<int> segs;
  char checksum;

  void parse_str(string s) {
    vector<string> tokens;
    auto pos = 0;
    while ((pos = s.find('-')) != string::npos) {
      tokens.push_back(s.substr(0, pos));
      s.erase(0, pos + 1);
    }
    if (!s.empty()) {
      tokens.push_back(s);
    }
    if (tokens.size() != 4) {
      throw invalid_argument("invalid ISBN");
    }
    for (auto i = 0; i < 3; ++i) {
      segs[i] = stoi(tokens[i]);
    }
    checksum = tokens[3][0];
  }
};

int main() {
  int n;
  cin >> n;
  while (n--) {
    ISBN isbn;
    cin >> isbn;
    if (isbn.is_valid()) {
      cout << "Right" << endl;
    } else {
      ISBN fixed(isbn.get_segs());
      cout << fixed << endl;
    }
  }
}
