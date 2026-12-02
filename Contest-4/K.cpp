#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

struct Point {
  int x;
  int y;
  long long w;
};

struct Node {
  std::vector<int> y;
  std::vector<long long> tree;
};

struct Fenwick {
  std::vector<int> x;
  std::vector<Node> nodes;
};

void Build(Fenwick& tree, const std::vector<Point>& a) {
  for (const Point& p : a) {
    tree.x.push_back(p.x);
  }
  std::sort(tree.x.begin(), tree.x.end());
  tree.x.erase(std::unique(tree.x.begin(), tree.x.end()), tree.x.end());
  int n = static_cast<int>(tree.x.size());
  tree.nodes.resize(n + 1);
  for (const Point& p : a) {
    int pos =
        static_cast<int>(std::lower_bound(tree.x.begin(), tree.x.end(), p.x) -
                         tree.x.begin()) +
        1;
    for (int i = pos; i <= n; i += i & -i) {
      tree.nodes[i].y.push_back(p.y);
    }
  }
  for (int i = 1; i <= n; ++i) {
    Node& node = tree.nodes[i];
    std::sort(node.y.begin(), node.y.end());
    node.y.erase(std::unique(node.y.begin(), node.y.end()), node.y.end());
    node.tree.resize(node.y.size() + 1, 0);
  }
}

void Add(Fenwick& tree, int x, int y, long long delta) {
  int n = static_cast<int>(tree.x.size());
  int pos = static_cast<int>(std::lower_bound(tree.x.begin(), tree.x.end(), x) -
                             tree.x.begin()) +
            1;
  for (int i = pos; i <= n; i += i & -i) {
    Node& node = tree.nodes[i];
    int p = static_cast<int>(std::lower_bound(node.y.begin(), node.y.end(), y) -
                             node.y.begin()) +
            1;
    int size = static_cast<int>(node.tree.size());
    for (int j = p; j < size; j += j & -j) {
      node.tree[j] += delta;
    }
  }
}

long long Sum(const Fenwick& tree, int x, int y) {
  int pos = static_cast<int>(std::upper_bound(tree.x.begin(), tree.x.end(), x) -
                             tree.x.begin());
  long long ans = 0;
  for (int i = pos; i > 0; i -= i & -i) {
    const Node& node = tree.nodes[i];
    int p = static_cast<int>(std::upper_bound(node.y.begin(), node.y.end(), y) -
                             node.y.begin());
    for (int j = p; j > 0; j -= j & -j) {
      ans += node.tree[j];
    }
  }
  return ans;
}

int main() {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int n;
  std::cin >> n;
  std::vector<Point> a(n);
  for (int i = 0; i < n; ++i) {
    std::cin >> a[i].x >> a[i].y >> a[i].w;
  }
  Fenwick tree;
  Build(tree, a);
  for (const Point& p : a) {
    Add(tree, p.x, p.y, p.w);
  }

  int q;
  std::cin >> q;
  for (int j = 0; j < q; ++j) {
    std::string cmd;
    std::cin >> cmd;
    if (cmd == "get") {
      int x;
      int y;
      std::cin >> x >> y;
      std::cout << Sum(tree, x, y) << '\n';
    } else {
      int i;
      long long w;
      std::cin >> i >> w;
      --i;
      Add(tree, a[i].x, a[i].y, w - a[i].w);
      a[i].w = w;
    }
  }
}
