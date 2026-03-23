#include <iostream>
#include <string>
#include <vector>

using namespace std;

class BigInt {
  string digits;

public:
  // Constructors:
  BigInt(unsigned long long n = 0);
  BigInt(string &);
  BigInt(BigInt &);

  // Helper Functions:
  friend void divide_by_2(BigInt &a);
  friend bool Null(const BigInt &);
  friend int Length(const BigInt &);
  int operator[](const int) const;

  // Multiplication and Division
  friend BigInt &operator*=(BigInt &, const BigInt &);
  friend BigInt operator*(const BigInt &, const BigInt &);

  friend ostream &operator<<(ostream &, const BigInt &);
  friend istream &operator>>(istream &, BigInt &);
};

BigInt::BigInt(string &s) {
  digits = "";
  int n = s.size();
  for (int i = n - 1; i >= 0; i--) {
    if (!isdigit(s[i]))
      throw("ERROR");
    digits.push_back(s[i] - '0');
  }
}
BigInt::BigInt(unsigned long long nr) {
  do {
    digits.push_back(nr % 10);
    nr /= 10;
  } while (nr);
}
BigInt::BigInt(BigInt &a) { digits = a.digits; }

bool Null(const BigInt &a) {
  if (a.digits.size() == 1 && a.digits[0] == 0)
    return true;
  return false;
}
int Length(const BigInt &a) { return a.digits.size(); }
int BigInt::operator[](const int index) const {
  if (digits.size() <= index || index < 0)
    throw("ERROR");
  return digits[index];
}
BigInt &operator*=(BigInt &a, const BigInt &b) {
  if (Null(a) || Null(b)) {
    a = BigInt();
    return a;
  }
  int n = a.digits.size(), m = b.digits.size();
  vector<int> v(n + m, 0);
  for (int i = 0; i < n; i++)
    for (int j = 0; j < m; j++) {
      v[i + j] += (a.digits[i]) * (b.digits[j]);
    }
  n += m;
  a.digits.resize(v.size());
  for (int s, i = 0, t = 0; i < n; i++) {
    s = t + v[i];
    v[i] = s % 10;
    t = s / 10;
    a.digits[i] = v[i];
  }
  for (int i = n - 1; i >= 1 && !v[i]; i--)
    a.digits.pop_back();
  return a;
}
BigInt operator*(const BigInt &a, const BigInt &b) {
  BigInt temp;
  temp = a;
  temp *= b;
  return temp;
}

void divide_by_2(BigInt &a) {
  int add = 0;
  for (int i = a.digits.size() - 1; i >= 0; i--) {
    int digit = (a.digits[i] >> 1) + add;
    add = ((a.digits[i] & 1) * 5);
    a.digits[i] = digit;
  }
  while (a.digits.size() > 1 && !a.digits.back())
    a.digits.pop_back();
}

ostream &operator<<(ostream &out, const BigInt &a) {
  for (int i = a.digits.size() - 1; i >= 0; i--)
    cout << (short)a.digits[i];
  return cout;
}

istream &operator>>(istream &in, BigInt &a) {
  string s;
  if (!(in >> s))
    return in;

  a.digits.clear();
  int n = s.size();

  for (int i = n - 1; i >= 0; i--) {
    if (!isdigit(s[i])) {
      throw runtime_error("INVALID NUMBER");
    }
    a.digits.push_back(s[i] - '0');
  }

  // Remove leading zeros which
  // are at the BACK of the digits string
  while (a.digits.size() > 1 && a.digits.back() == 0) {
    a.digits.pop_back();
  }

  return in;
}

int main() {
  int a;
  BigInt s(1);
  cin >> a;
  for (int i = 1; i <= a; ++i) {
    s *= i;
  }
  cout << s << endl;
}
