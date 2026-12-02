#include <algorithm>
#include <iostream>
#include <vector>

struct Event {
  int value;
  int l;
  int r;
  int id;
  int sign;
};

bool Compare(const Event& a, const Event& b) { return a.value < b.value; }

void Add(std::vector<int>& tree, int p) {
  int n = static_cast<int>(tree.size());
  while (p < n) {
    ++tree[p];
    p += p & -p;
  }
}

int Sum(const std::vector<int>& tree, int p) {
  int ans = 0;
  while (p > 0) {
    ans += tree[p];
    p -= p & -p;
  }
  return ans;
}

int main() {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int n;
  int q;
  std::cin >> n >> q;
  std::vector<int> pos(n + 1);
  for (int i = 1; i <= n; ++i) {
    int x;
    std::cin >> x;
    pos[x] = i;
  }

  std::vector<Event> events;
  events.reserve(2 * q);
  for (int i = 0; i < q; ++i) {
    int l;
    int r;
    int x;
    int y;
    std::cin >> l >> r >> x >> y;
    events.push_back({x - 1, l, r, i, -1});
    events.push_back({y, l, r, i, 1});
  }
  std::sort(events.begin(), events.end(), Compare);

  std::vector<int> tree(n + 1, 0);
  std::vector<int> ans(q, 0);
  int current = 0;
  for (const Event& e : events) {
    while (current < e.value) {
      ++current;
      Add(tree, pos[current]);
    }
    int count = Sum(tree, e.r) - Sum(tree, e.l - 1);
    ans[e.id] += e.sign * count;
  }
  for (int i = 0; i < q; ++i) {
    std::cout << ans[i] << '\n';
  }
}
