#include <algorithm>
#include <chrono>
#include <ctime>
#include <iomanip>
#include <iostream>
#include <iterator>
#include <string>
#include <vector>

using namespace std;

using Clock = chrono::system_clock;
using TimePoint = chrono::time_point<Clock>;

int main() {
  int days;
  cin >> days;
  auto this_century = TimePoint(chrono::seconds(946688400));
  auto elapsed_duration = chrono::hours(24 * days);
  auto ans = chrono::system_clock::to_time_t(this_century + elapsed_duration);
  cout << put_time(localtime(&ans), "%Y-%m-%d %A") << endl;
}
