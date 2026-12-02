#include <iostream>
#include <vector>

struct Node {
  int first;
  int second;
};

void Add(Node& node, int id, const std::vector<int>& a) {
  if (id == -1 || id == node.first || id == node.second) {
    return;
  }
  if (node.first == -1 || a[id] < a[node.first]) {
    node.second = node.first;
    node.first = id;
  } else if (node.second == -1 || a[id] < a[node.second]) {
    node.second = id;
  }
}

Node Merge(const Node& left, const Node& right, const std::vector<int>& a) {
  Node ans{-1, -1};
  Add(ans, left.first, a);
  Add(ans, left.second, a);
  Add(ans, right.first, a);
  Add(ans, right.second, a);
  return ans;
}

int main() {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int n;
  int q;
  std::cin >> n >> q;
  std::vector<int> a(n);
  for (int i = 0; i < n; ++i) {
    std::cin >> a[i];
  }

  std::vector<int> lg(n + 1, 0);
  for (int i = 2; i <= n; ++i) {
    lg[i] = lg[i / 2] + 1;
  }

  std::vector<std::vector<Node>> st(lg[n] + 1, std::vector<Node>(n, {-1, -1}));
  for (int i = 0; i < n; ++i) {
    st[0][i] = {i, -1};
  }
  for (int j = 1; j <= lg[n]; ++j) {
    int len = 1 << j;
    for (int i = 0; i + len <= n; ++i) {
      st[j][i] = Merge(st[j - 1][i], st[j - 1][i + len / 2], a);
    }
  }

  for (int i = 0; i < q; ++i) {
    int l;
    int r;
    std::cin >> l >> r;
    --l;
    --r;
    int j = lg[r - l + 1];
    int len = 1 << j;
    Node ans = Merge(st[j][l], st[j][r - len + 1], a);
    std::cout << a[ans.second] << '\n';
  }
}
