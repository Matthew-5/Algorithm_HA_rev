#include <iostream>
#include <vector>

struct Node {
  long long score = 0;
  long long coins = 0;
  long long lazy = 0;
  int left = 0;
  int right = 0;
  int height = 0;
  int size = 0;
};

void Apply(std::vector<Node>& tree, int v, long long delta) {
  if (v == 0) {
    return;
  }
  tree[v].coins += delta;
  tree[v].lazy += delta;
}

void Push(std::vector<Node>& tree, int v) {
  if (tree[v].lazy != 0) {
    Apply(tree, tree[v].left, tree[v].lazy);
    Apply(tree, tree[v].right, tree[v].lazy);
    tree[v].lazy = 0;
  }
}

void Update(std::vector<Node>& tree, int v) {
  int left = tree[v].left;
  int right = tree[v].right;
  int left_height = tree[left].height;
  int right_height = tree[right].height;
  tree[v].height =
      (left_height > right_height ? left_height : right_height) + 1;
  tree[v].size = tree[left].size + tree[right].size + 1;
}

int Build(std::vector<Node>& tree, int l, int r) {
  if (l >= r) {
    return 0;
  }
  int m = l + (r - l) / 2;
  tree[m].left = Build(tree, l, m);
  tree[m].right = Build(tree, m + 1, r);
  Update(tree, m);
  return m;
}

int RotateLeft(std::vector<Node>& tree, int v) {
  Push(tree, v);
  int u = tree[v].right;
  Push(tree, u);
  tree[v].right = tree[u].left;
  tree[u].left = v;
  Update(tree, v);
  Update(tree, u);
  return u;
}

int RotateRight(std::vector<Node>& tree, int v) {
  Push(tree, v);
  int u = tree[v].left;
  Push(tree, u);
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

bool Less(const std::vector<Node>& tree, int a, int b) {
  if (tree[a].score != tree[b].score) {
    return tree[a].score < tree[b].score;
  }
  return a < b;
}

int Insert(std::vector<Node>& tree, int v, int id) {
  if (v == 0) {
    return id;
  }
  Push(tree, v);
  if (Less(tree, id, v)) {
    tree[v].left = Insert(tree, tree[v].left, id);
  } else {
    tree[v].right = Insert(tree, tree[v].right, id);
  }
  return Balance(tree, v);
}

int ExtractMin(std::vector<Node>& tree, int v, int& minimum) {
  Push(tree, v);
  if (tree[v].left == 0) {
    minimum = v;
    return tree[v].right;
  }
  tree[v].left = ExtractMin(tree, tree[v].left, minimum);
  return Balance(tree, v);
}

int Remove(std::vector<Node>& tree, int v, int id) {
  Push(tree, v);
  if (v == id) {
    if (tree[v].right == 0) {
      return tree[v].left;
    }
    int minimum;
    int right = ExtractMin(tree, tree[v].right, minimum);
    tree[minimum].left = tree[v].left;
    tree[minimum].right = right;
    return Balance(tree, minimum);
  }
  if (Less(tree, id, v)) {
    tree[v].left = Remove(tree, tree[v].left, id);
  } else {
    tree[v].right = Remove(tree, tree[v].right, id);
  }
  return Balance(tree, v);
}

int Rank(const std::vector<Node>& tree, int v, long long score) {
  int ans = 0;
  while (v != 0) {
    if (tree[v].score > score) {
      ans += tree[tree[v].right].size + 1;
      v = tree[v].left;
    } else {
      v = tree[v].right;
    }
  }
  return ans;
}

void AddLess(std::vector<Node>& tree, int v, long long score, int delta) {
  if (v == 0) {
    return;
  }
  Push(tree, v);
  if (tree[v].score < score) {
    Apply(tree, tree[v].left, delta);
    tree[v].coins += delta;
    AddLess(tree, tree[v].right, score, delta);
  } else {
    AddLess(tree, tree[v].left, score, delta);
  }
}

int Change(std::vector<Node>& tree, int root, int id, long long delta) {
  if (delta == 0) {
    return root;
  }
  long long old_score = tree[id].score;
  long long new_score = old_score + delta;
  root = Remove(tree, root, id);
  int before = Rank(tree, root, old_score);
  int after = Rank(tree, root, new_score);
  tree[id].coins += before > after ? before - after : after - before;

  long long low = old_score < new_score ? old_score : new_score;
  long long high = old_score > new_score ? old_score : new_score;
  AddLess(tree, root, high, 1);
  AddLess(tree, root, low, -1);

  tree[id].score = new_score;
  tree[id].left = 0;
  tree[id].right = 0;
  tree[id].height = 1;
  tree[id].size = 1;
  tree[id].lazy = 0;
  return Insert(tree, root, id);
}

void Collect(std::vector<Node>& tree, int v) {
  if (v == 0) {
    return;
  }
  Push(tree, v);
  Collect(tree, tree[v].left);
  Collect(tree, tree[v].right);
}

int main() {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int n;
  int q;
  std::cin >> n >> q;
  std::vector<Node> tree(n + 1);
  int root = Build(tree, 1, n + 1);
  for (int i = 0; i < q; ++i) {
    int id;
    long long delta;
    std::cin >> id >> delta;
    root = Change(tree, root, id, delta);
  }
  Collect(tree, root);
  for (int i = 1; i <= n; ++i) {
    std::cout << tree[i].coins << ' ';
  }
  std::cout << '\n';
}
