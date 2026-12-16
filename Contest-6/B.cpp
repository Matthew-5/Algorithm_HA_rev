#include <iostream>
#include <random>
#include <vector>

constexpr long long cHashPrime = 1000000007;

struct Node {
  int value;
  int count;
  int next;
};

struct HashTable {
  std::vector<int> head;
  std::vector<Node> nodes;
  long long multiplier;
  long long shift;
};

void Init(HashTable& table, int n) {
  int size = 1;
  while (size < n) {
    size *= 2;
  }
  table.head.resize(size, -1);
  table.nodes.reserve(n);

  std::random_device device;
  std::mt19937 gen(device());
  std::uniform_int_distribution<long long> multiplier(1, cHashPrime - 1);
  std::uniform_int_distribution<long long> shift(0, cHashPrime - 1);
  table.multiplier = multiplier(gen);
  table.shift = shift(gen);
}

int Hash(const HashTable& table, int x) {
  int size = static_cast<int>(table.head.size());
  return static_cast<int>((table.multiplier * x + table.shift) % cHashPrime %
                          size);
}

int Find(const HashTable& table, int x) {
  int v = table.head[Hash(table, x)];
  while (v != -1) {
    if (table.nodes[v].value == x) {
      return v;
    }
    v = table.nodes[v].next;
  }
  return -1;
}

void Insert(HashTable& table, int x) {
  int v = Find(table, x);
  if (v != -1) {
    ++table.nodes[v].count;
    return;
  }
  int pos = Hash(table, x);
  v = static_cast<int>(table.nodes.size());
  table.nodes.push_back({x, 1, table.head[pos]});
  table.head[pos] = v;
}

bool Take(HashTable& table, int x) {
  int v = Find(table, x);
  if (v == -1 || table.nodes[v].count == 0) {
    return false;
  }
  --table.nodes[v].count;
  return true;
}

int main() {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int n;
  std::cin >> n;
  HashTable table;
  Init(table, n);
  for (int i = 0; i < n; ++i) {
    int x;
    std::cin >> x;
    Insert(table, x);
  }

  int m;
  std::cin >> m;
  std::vector<int> ans;
  ans.reserve(n < m ? n : m);
  for (int i = 0; i < m; ++i) {
    int x;
    std::cin >> x;
    if (Take(table, x)) {
      ans.push_back(x);
    }
  }

  std::cout << ans.size() << '\n';
  for (int x : ans) {
    std::cout << x << ' ';
  }
  std::cout << '\n';
}
