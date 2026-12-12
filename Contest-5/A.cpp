#include <iostream>
#include <vector>

constexpr int cMod = 1000000000;

struct Node {
  int value;
  int left;
  int right;
  int height;
};

void Update(std::vector<Node>& tree, int v) {
  int left = tree[tree[v].left].height;
  int right = tree[tree[v].right].height;
  tree[v].height = (left > right ? left : right) + 1;
}

int RotateLeft(std::vector<Node>& tree, int v) {
  int u = tree[v].right;
  tree[v].right = tree[u].left;
  tree[u].left = v;
  Update(tree, v);
  Update(tree, u);
  return u;
}

int RotateRight(std::vector<Node>& tree, int v) {
  int u = tree[v].left;
  tree[v].left = tree[u].right;
  tree[u].right = v;
  Update(tree, v);
  Update(tree, u);
  return u;
}

int Balance(std::vector<Node>& tree, int v) {
  Update(tree, v);
  int left = tree[v].left;
  int right = tree[v].right;
  if (tree[left].height - tree[right].height == 2) {
    if (tree[tree[left].right].height > tree[tree[left].left].height) {
      tree[v].left = RotateLeft(tree, left);
    }
    return RotateRight(tree, v);
  }
  if (tree[right].height - tree[left].height == 2) {
    if (tree[tree[right].left].height > tree[tree[right].right].height) {
      tree[v].right = RotateRight(tree, right);
    }
    return RotateLeft(tree, v);
  }
  return v;
}

int Insert(std::vector<Node>& tree, int v, int x) {
  if (v == 0) {
    tree.push_back({x, 0, 0, 1});
    return static_cast<int>(tree.size()) - 1;
  }
  if (x == tree[v].value) {
    return v;
  }
  if (x < tree[v].value) {
    int left = Insert(tree, tree[v].left, x);
    tree[v].left = left;
  } else {
    int right = Insert(tree, tree[v].right, x);
    tree[v].right = right;
  }
  return Balance(tree, v);
}

int LowerBound(const std::vector<Node>& tree, int v, int x) {
  int ans = -1;
  while (v != 0) {
    if (tree[v].value >= x) {
      ans = tree[v].value;
      v = tree[v].left;
    } else {
      v = tree[v].right;
    }
  }
  return ans;
}

int main() {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int q;
  std::cin >> q;
  std::vector<Node> tree;
  tree.reserve(q + 1);
  tree.push_back({0, 0, 0, 0});
  int root = 0;
  int last = 0;
  bool after_query = false;
  for (int i = 0; i < q; ++i) {
    char cmd;
    int x;
    std::cin >> cmd >> x;
    if (cmd == '+') {
      if (after_query) {
        x = (x + last) % cMod;
      }
      root = Insert(tree, root, x);
      after_query = false;
    } else {
      last = LowerBound(tree, root, x);
      std::cout << last << '\n';
      after_query = true;
    }
  }
}
