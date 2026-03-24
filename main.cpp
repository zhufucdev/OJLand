#include <algorithm>
#include <iostream>
#include <iterator>
#include <string>
#include <vector>

using namespace std;

int main() {
  string n;
  cin >> n;
  if (n.length() < 11) {
    cout << "Too short" << endl;
    return 1;
  }
  cout << '6' << n.substr(n.length() - 5) << endl;
}
