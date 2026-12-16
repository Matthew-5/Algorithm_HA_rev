#include <iostream>
#include <random>
#include <string>
#include <vector>

constexpr int cAlphabetSize = 26;
constexpr long long cHashPrime = 1000000007;

struct Node {
  std::string value;
  int hash;
  int next;
};

struct HashTable {
  std::vector<int> head;
  std::vector<Node> nodes;
  long long base;
};

void Normalize(std::string& s) {
  int letters[cAlphabetSize];
  for (int& x : letters) {
    x = -1;
  }
  int count = 0;
  for (char& c : s) {
    int i = c - 'a';
    if (letters[i] == -1) {
      letters[i] = count;
      ++count;
    }
    c = static_cast<char>('a' + letters[i]);
  }
}

void Init(HashTable& table, int q) {
  int size = 1;
  while (size < q) {
    size *= 2;
  }
  table.head.resize(size, -1);
  table.nodes.reserve(q);

  std::random_device device;
  std::mt19937 gen(device());
  std::uniform_int_distribution<long long> base(cAlphabetSize + 1,
                                                cHashPrime - 1);
  table.base = base(gen);
}

int Hash(const HashTable& table, const std::string& s) {
  long long hash = 0;
  for (char c : s) {
    hash = (hash * table.base + c - 'a' + 1) % cHashPrime;
  }
  return static_cast<int>(hash);
}

int Find(const HashTable& table, const std::string& s, int hash) {
  int pos = hash % static_cast<int>(table.head.size());
  int v = table.head[pos];
  while (v != -1) {
    if (table.nodes[v].hash == hash && table.nodes[v].value == s) {
      return v;
    }
    v = table.nodes[v].next;
  }
  return -1;
}

void Insert(HashTable& table, const std::string& s, int hash) {
  if (Find(table, s, hash) != -1) {
    return;
  }
  int pos = hash % static_cast<int>(table.head.size());
  int v = static_cast<int>(table.nodes.size());
  table.nodes.push_back({s, hash, table.head[pos]});
  table.head[pos] = v;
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
    std::string s;
    std::cin >> type >> s;
    Normalize(s);
    int hash = Hash(table, s);
    if (type == '+') {
      Insert(table, s, hash);
    } else {
      std::cout << (Find(table, s, hash) != -1 ? "YES\n" : "NO\n");
    }
  }
}
