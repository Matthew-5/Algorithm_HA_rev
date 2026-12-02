#include <iostream>
#include <limits>
#include <vector>

struct Node {
  long long value;
  int id;
  int parent;
  int child;
  int sibling;
  int degree;
  int heap;
};

struct Heap {
  std::vector<int> roots;
  int min = 0;
};

struct State {
  std::vector<Node> nodes;
  std::vector<Heap> heaps;
  std::vector<int> where;
};

bool Less(const State& s, int u, int v) {
  if (s.nodes[u].value != s.nodes[v].value) {
    return s.nodes[u].value < s.nodes[v].value;
  }
  return s.nodes[u].id < s.nodes[v].id;
}

void SwapValue(State& s, int u, int v) {
  long long value = s.nodes[u].value;
  int id = s.nodes[u].id;
  s.nodes[u].value = s.nodes[v].value;
  s.nodes[u].id = s.nodes[v].id;
  s.nodes[v].value = value;
  s.nodes[v].id = id;
  s.where[s.nodes[u].id] = u;
  s.where[s.nodes[v].id] = v;
}

int Link(State& s, int u, int v) {
  if (Less(s, v, u)) {
    int temp = u;
    u = v;
    v = temp;
  }
  s.nodes[v].parent = u;
  s.nodes[v].sibling = s.nodes[u].child;
  s.nodes[u].child = v;
  ++s.nodes[u].degree;
  return u;
}

void AddTree(State& s, int h, int root) {
  Heap& heap = s.heaps[h];
  int d = s.nodes[root].degree;
  while (heap.roots[d] != 0) {
    int other = heap.roots[d];
    heap.roots[d] = 0;
    root = Link(s, root, other);
    ++d;
  }
  heap.roots[d] = root;
  s.nodes[root].heap = h;
  if (heap.min == 0 || Less(s, root, heap.min)) {
    heap.min = root;
  }
}

void FindMin(State& s, int h) {
  int best = 0;
  for (int root : s.heaps[h].roots) {
    if (root != 0 && (best == 0 || Less(s, root, best))) {
      best = root;
    }
  }
  s.heaps[h].min = best;
}

void Insert(State& s, int h, long long x, int id) {
  int node = static_cast<int>(s.nodes.size());
  s.nodes.push_back({x, id, 0, 0, 0, 0, h});
  s.where[id] = node;
  AddTree(s, h, node);
}

void Meld(State& s, int a, int b) {
  if (a == b) {
    return;
  }
  int size = static_cast<int>(s.heaps[a].roots.size());
  for (int d = 0; d < size; ++d) {
    int root = s.heaps[a].roots[d];
    if (root != 0) {
      s.heaps[a].roots[d] = 0;
      AddTree(s, b, root);
    }
  }
  s.heaps[a].min = 0;
}

long long ExtractMin(State& s, int h) {
  Heap& heap = s.heaps[h];
  int root = heap.min;
  long long value = s.nodes[root].value;
  heap.roots[s.nodes[root].degree] = 0;
  heap.min = 0;
  s.where[s.nodes[root].id] = 0;

  int child = s.nodes[root].child;
  while (child != 0) {
    int next = s.nodes[child].sibling;
    s.nodes[child].parent = 0;
    s.nodes[child].sibling = 0;
    AddTree(s, h, child);
    child = next;
  }
  FindMin(s, h);
  return value;
}

int DeleteElement(State& s, int id) {
  int u = s.where[id];
  s.nodes[u].value = std::numeric_limits<long long>::min();
  while (s.nodes[u].parent != 0) {
    int parent = s.nodes[u].parent;
    SwapValue(s, u, parent);
    u = parent;
  }
  int h = s.nodes[u].heap;
  s.heaps[h].min = u;
  ExtractMin(s, h);
  return h;
}

void Init(State& s, int n, int q) {
  int slots = 1;
  while ((1LL << slots) <= q) {
    ++slots;
  }
  s.heaps.resize(n + 1);
  for (int i = 1; i <= n; ++i) {
    s.heaps[i].roots.resize(slots);
  }
  s.nodes.reserve(q + 1);
  s.nodes.push_back({0, 0, 0, 0, 0, 0, 0});
  s.where.resize(q + 1);
}

int main() {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int n;
  int q;
  std::cin >> n >> q;
  State s;
  Init(s, n, q);
  int added = 0;

  for (int j = 0; j < q; ++j) {
    int type;
    std::cin >> type;
    if (type == 0) {
      int a;
      int x;
      std::cin >> a >> x;
      Insert(s, a, x, ++added);
    } else if (type == 1) {
      int a;
      int b;
      std::cin >> a >> b;
      Meld(s, a, b);
    } else if (type == 2) {
      int id;
      std::cin >> id;
      DeleteElement(s, id);
    } else if (type == 3) {
      int id;
      int x;
      std::cin >> id >> x;
      int h = DeleteElement(s, id);
      Insert(s, h, x, id);
    } else if (type == 4) {
      int a;
      std::cin >> a;
      std::cout << s.nodes[s.heaps[a].min].value << '\n';
    } else if (type == 5) {
      int a;
      std::cin >> a;
      ExtractMin(s, a);
    }
  }
}
