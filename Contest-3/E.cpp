#include <deque>
#include <iostream>

int main() {
  int n;
  std::cin >> n;

  std::deque<int> left;
  std::deque<int> right;

  for (int i = 0; i < n; ++i) {
    char c;
    std::cin >> c;

    if (c == '+') {
      int x;
      std::cin >> x;
      right.push_back(x);
    } else if (c == '*') {
      int x;
      std::cin >> x;
      left.push_back(x);
    } else {
      std::cout << left.front() << '\n';
      left.pop_front();
    }

    if (left.size() < right.size()) {
      left.push_back(right.front());
      right.pop_front();
    } else if (left.size() > right.size() + 1) {
      right.push_front(left.back());
      left.pop_back();
    }
  }
}
