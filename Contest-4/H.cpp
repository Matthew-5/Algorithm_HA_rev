#include <algorithm>
#include <iostream>
#include <vector>

struct Event {
  int x;
  int l;
  int r;
  int type;
};

struct Tree {
  std::vector<int> y;
  std::vector<int> count;
  std::vector<long long> len;
};

bool Compare(const Event& a, const Event& b) { return a.x < b.x; }

void Pull(Tree& tree, int v, int l, int r) {
  if (tree.count[v] > 0) {
    tree.len[v] = tree.y[r] - tree.y[l];
  } else if (r - l == 1) {
    tree.len[v] = 0;
  } else {
    tree.len[v] = tree.len[2 * v] + tree.len[2 * v + 1];
  }
}

void Update(Tree& tree, int v, int l, int r, const Event& e) {
  if (r <= e.l || e.r <= l) {
    return;
  }
  if (e.l <= l && r <= e.r) {
    tree.count[v] += e.type;
  } else {
    int m = (l + r) / 2;
    Update(tree, 2 * v, l, m, e);
    Update(tree, 2 * v + 1, m, r, e);
  }
  Pull(tree, v, l, r);
}

long long Area(std::vector<Event>& events, Tree& tree) {
  std::sort(events.begin(), events.end(), Compare);
  int m = static_cast<int>(tree.y.size());
  int last = events[0].x;
  long long ans = 0;
  for (Event& e : events) {
    ans += tree.len[1] * (e.x - last);
    e.l = static_cast<int>(std::lower_bound(tree.y.begin(), tree.y.end(), e.l) -
                           tree.y.begin());
    e.r = static_cast<int>(std::lower_bound(tree.y.begin(), tree.y.end(), e.r) -
                           tree.y.begin());
    Update(tree, 1, 0, m - 1, e);
    last = e.x;
  }
  return ans;
}

int main() {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int n;
  std::cin >> n;
  std::vector<Event> events;
  Tree tree;
  for (int i = 0; i < n; ++i) {
    int x1;
    int y1;
    int x2;
    int y2;
    std::cin >> x1 >> y1 >> x2 >> y2;
    if (x1 == x2 || y1 == y2) {
      continue;
    }
    events.push_back({x1, y1, y2, 1});
    events.push_back({x2, y1, y2, -1});
    tree.y.push_back(y1);
    tree.y.push_back(y2);
  }
  if (events.empty()) {
    std::cout << 0 << '\n';
    return 0;
  }
  std::sort(tree.y.begin(), tree.y.end());
  tree.y.erase(std::unique(tree.y.begin(), tree.y.end()), tree.y.end());
  tree.count.resize(4 * tree.y.size(), 0);
  tree.len.resize(4 * tree.y.size(), 0);
  std::cout << Area(events, tree) << '\n';
}
