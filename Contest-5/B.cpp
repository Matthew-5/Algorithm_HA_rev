#include <iostream>
#include <string>
#include <vector>

struct Node {
  int value = 0;
  int left = 0;
  int right = 0;
  int parent = 0;
  int size = 0;
};

struct SplayTree {
  std::vector<Node> tree = std::vector<Node>(1);
  std::vector<int> free_nodes;
  int root = 0;

  void Update(int v) {
    tree[v].size = tree[tree[v].left].size + tree[tree[v].right].size + 1;
  }

  void Rotate(int v) {
    int p = tree[v].parent;
    int g = tree[p].parent;
    if (tree[p].left == v) {
      tree[p].left = tree[v].right;
      if (tree[v].right != 0) {
        tree[tree[v].right].parent = p;
      }
      tree[v].right = p;
    } else {
      tree[p].right = tree[v].left;
      if (tree[v].left != 0) {
        tree[tree[v].left].parent = p;
      }
      tree[v].left = p;
    }
    tree[p].parent = v;
    tree[v].parent = g;
    if (g == 0) {
      root = v;
    } else if (tree[g].left == p) {
      tree[g].left = v;
    } else {
      tree[g].right = v;
    }
    Update(p);
    Update(v);
  }

  void Splay(int v) {
    while (tree[v].parent != 0) {
      int p = tree[v].parent;
      int g = tree[p].parent;
      if (g != 0) {
        if ((tree[p].left == v) == (tree[g].left == p)) {
          Rotate(p);
        } else {
          Rotate(v);
        }
      }
      Rotate(v);
    }
  }

  int Find(int x) {
    int v = root;
    int last = 0;
    while (v != 0) {
      last = v;
      if (tree[v].value == x) {
        break;
      }
      v = x < tree[v].value ? tree[v].left : tree[v].right;
    }
    if (last != 0) {
      Splay(last);
    }
    return v;
  }

  int NewNode(int x) {
    int v;
    if (free_nodes.empty()) {
      v = static_cast<int>(tree.size());
      tree.push_back({});
    } else {
      v = free_nodes.back();
      free_nodes.pop_back();
    }
    tree[v] = {x, 0, 0, 0, 1};
    return v;
  }

  void Insert(int x) {
    if (Find(x) != 0) {
      return;
    }
    int v = NewNode(x);
    if (root == 0) {
      root = v;
      return;
    }
    if (x < tree[root].value) {
      tree[v].left = tree[root].left;
      tree[v].right = root;
      tree[root].left = 0;
    } else {
      tree[v].right = tree[root].right;
      tree[v].left = root;
      tree[root].right = 0;
    }
    if (tree[v].left != 0) {
      tree[tree[v].left].parent = v;
    }
    if (tree[v].right != 0) {
      tree[tree[v].right].parent = v;
    }
    Update(root);
    Update(v);
    root = v;
  }

  void Erase(int x) {
    if (Find(x) == 0) {
      return;
    }
    int v = root;
    int left = tree[v].left;
    int right = tree[v].right;
    if (left != 0) {
      tree[left].parent = 0;
    }
    if (right != 0) {
      tree[right].parent = 0;
    }
    root = right;
    if (left != 0) {
      root = left;
      int u = left;
      while (tree[u].right != 0) {
        u = tree[u].right;
      }
      Splay(u);
      tree[root].right = right;
      if (right != 0) {
        tree[right].parent = root;
      }
      Update(root);
    }
    free_nodes.push_back(v);
  }

  int Neighbor(int x, bool next) {
    int v = root;
    int last = 0;
    int ans = 0;
    while (v != 0) {
      last = v;
      if (next) {
        if (tree[v].value > x) {
          ans = v;
          v = tree[v].left;
        } else {
          v = tree[v].right;
        }
      } else {
        if (tree[v].value < x) {
          ans = v;
          v = tree[v].right;
        } else {
          v = tree[v].left;
        }
      }
    }
    if (last != 0) {
      Splay(last);
    }
    return ans;
  }

  int Kth(int k) {
    if (k < 0 || k >= tree[root].size) {
      return 0;
    }
    int v = root;
    while (v != 0) {
      int left_size = tree[tree[v].left].size;
      if (k == left_size) {
        Splay(v);
        return v;
      }
      if (k < left_size) {
        v = tree[v].left;
      } else {
        k -= left_size + 1;
        v = tree[v].right;
      }
    }
    return 0;
  }

  void Print(int v) const {
    if (v == 0) {
      std::cout << "none\n";
    } else {
      std::cout << tree[v].value << '\n';
    }
  }
};

int main() {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(nullptr);

  SplayTree tree;
  std::string cmd;
  int x;
  while (std::cin >> cmd >> x) {
    if (cmd == "insert") {
      tree.Insert(x);
    } else if (cmd == "delete") {
      tree.Erase(x);
    } else if (cmd == "exists") {
      std::cout << (tree.Find(x) != 0 ? "true\n" : "false\n");
    } else if (cmd == "next") {
      tree.Print(tree.Neighbor(x, true));
    } else if (cmd == "prev") {
      tree.Print(tree.Neighbor(x, false));
    } else if (cmd == "kth") {
      tree.Print(tree.Kth(x));
    }
  }
}
