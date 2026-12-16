#include <cstdint>
#include <iostream>
#include <random>
#include <vector>

constexpr int cHashBits = 64;

struct Point {
  long long x;
  long long y;
};

struct Node {
  long long dist;
  int count;
  int next;
};

struct HashTable {
  std::vector<int> head;
  std::vector<Node> nodes;
  std::uint64_t multiplier;
  int shift;
};

void Init(HashTable& table, int n) {
  int size = 1;
  table.shift = cHashBits;
  while (size < n) {
    size *= 2;
    --table.shift;
  }
  table.head.resize(size, -1);
  table.nodes.reserve(n);

  std::random_device device;
  std::mt19937_64 gen(device());
  table.multiplier = gen() | 1;
}

int Add(HashTable& table, long long dist) {
  std::uint64_t hash = static_cast<std::uint64_t>(dist) * table.multiplier;
  int pos = static_cast<int>(hash >> table.shift);
  int v = table.head[pos];
  while (v != -1) {
    if (table.nodes[v].dist == dist) {
      ++table.nodes[v].count;
      return table.nodes[v].count - 1;
    }
    v = table.nodes[v].next;
  }
  int id = static_cast<int>(table.nodes.size());
  table.nodes.push_back({dist, 1, table.head[pos]});
  table.head[pos] = id;
  return 0;
}

long long DistanceSquared(const Point& a, const Point& b) {
  long long dx = a.x - b.x;
  long long dy = a.y - b.y;
  return dx * dx + dy * dy;
}

int main() {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int n;
  int t;
  std::cin >> n >> t;
  std::vector<Point> a(n);
  for (Point& p : a) {
    std::cin >> p.x >> p.y;
  }
  if (t == 2) {
    std::cout << 0 << '\n';
    return 0;
  }

  HashTable table;
  Init(table, n);
  long long ans = 0;
  for (int i = 0; i < n; ++i) {
    table.nodes.clear();
    table.head.assign(table.head.size(), -1);
    for (int j = 0; j < n; ++j) {
      if (i != j) {
        ans += Add(table, DistanceSquared(a[i], a[j]));
      }
    }
  }
  std::cout << ans << '\n';
}
