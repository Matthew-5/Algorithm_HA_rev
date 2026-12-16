#include <iostream>
#include <random>
#include <vector>

constexpr long long cHashPrime = 1000000007;

struct Node {
  int value;
  int next;
};

struct HashTable {
  std::vector<int> head;
  std::vector<Node> nodes;
  long long multiplier;
  long long shift;
};

void Init(HashTable& table, int q) {
  int size = 1;
  while (size < q) {
    size *= 2;
  }
  table.head.resize(size, -1);
  table.nodes.reserve(q);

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
  if (Find(table, x) != -1) {
    return;
  }
  int pos = Hash(table, x);
  int v = static_cast<int>(table.nodes.size());
  table.nodes.push_back({x, table.head[pos]});
  table.head[pos] = v;
}

void Erase(HashTable& table, int x) {
  int pos = Hash(table, x);
  int v = table.head[pos];
  int prev = -1;
  while (v != -1) {
    if (table.nodes[v].value == x) {
      if (prev == -1) {
        table.head[pos] = table.nodes[v].next;
      } else {
        table.nodes[prev].next = table.nodes[v].next;
      }
      return;
    }
    prev = v;
    v = table.nodes[v].next;
  }
}

int main() {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int q;
  std::cin >> q;
  HashTable table;
  Init(table, q);

  for (int i = 0; i < q; ++i) {
    char type;
    int x;
    std::cin >> type >> x;
    if (type == '+') {
      Insert(table, x);
    } else if (type == '-') {
      Erase(table, x);
    } else {
      std::cout << (Find(table, x) != -1 ? "YES\n" : "NO\n");
    }
  }
}
