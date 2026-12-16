#include <cstdint>
#include <iostream>
#include <random>
#include <string>
#include <vector>

constexpr int cBufferSize = 1 << 16;
constexpr int cDecimalBase = 10;
constexpr int cHashBits = 64;
constexpr int cMaxSquareSumFactor = 4;
constexpr int cBucketFactor = 2;

struct Input {
  char buffer[cBufferSize];
  int pos = 0;
  int size = 0;

  char ReadChar() {
    if (pos == size) {
      std::cin.read(buffer, cBufferSize);
      size = static_cast<int>(std::cin.gcount());
      pos = 0;
      if (size == 0) {
        return '\0';
      }
    }
    char c = buffer[pos];
    ++pos;
    return c;
  }

  char Next() {
    char c = ReadChar();
    while (c != '\0' && c <= ' ') {
      c = ReadChar();
    }
    return c;
  }

  long long ReadNumber() {
    char c = Next();
    bool negative = c == '-';
    if (negative) {
      c = ReadChar();
    }
    long long x = 0;
    while (c >= '0' && c <= '9') {
      x = x * cDecimalBase + (c - '0');
      c = ReadChar();
    }
    return negative ? -x : x;
  }
};

struct Hash {
  std::uint64_t multiplier = 0;
  int shift = 0;
};

struct Group {
  int head = -1;
  int size = 0;
};

struct Bucket {
  Hash hash;
  int start = -1;
};

struct HashTable {
  Hash hash;
  std::vector<Bucket> buckets;
  std::vector<int> slots;
  std::vector<long long> keys;
};

int InitSize(Hash& hash, int n) {
  int size = 2;
  hash.shift = cHashBits - 1;
  while (size < n) {
    size *= 2;
    --hash.shift;
  }
  return size;
}

int Index(const Hash& hash, long long x) {
  std::uint64_t value = static_cast<std::uint64_t>(x) * hash.multiplier;
  return static_cast<int>(value >> hash.shift);
}

void BuildBucket(HashTable& table, Bucket& bucket, const Group& group,
                 const std::vector<int>& next, std::mt19937_64& gen) {
  int size = InitSize(bucket.hash, cBucketFactor * group.size * group.size);
  bucket.start = static_cast<int>(table.slots.size());
  while (true) {
    bucket.hash.multiplier = gen() | 1;
    table.slots.resize(bucket.start + size, -1);
    int i = group.head;
    while (i != -1) {
      int pos = bucket.start + Index(bucket.hash, table.keys[i]);
      if (table.slots[pos] != -1) {
        break;
      }
      table.slots[pos] = i;
      i = next[i];
    }
    if (i == -1) {
      return;
    }
    table.slots.resize(bucket.start);
  }
}

void Build(HashTable& table) {
  std::random_device device;
  std::mt19937_64 gen(device());
  int n = static_cast<int>(table.keys.size());
  int size = InitSize(table.hash, n);
  std::vector<Group> groups;
  std::vector<int> next(n);
  long long sum;
  do {
    table.hash.multiplier = gen() | 1;
    groups.assign(size, {});
    for (int i = 0; i < n; ++i) {
      Group& group = groups[Index(table.hash, table.keys[i])];
      next[i] = group.head;
      group.head = i;
      ++group.size;
    }
    sum = 0;
    for (const Group& group : groups) {
      sum += 1LL * group.size * group.size;
    }
  } while (sum > cMaxSquareSumFactor * n);

  table.buckets.resize(size);
  table.slots.reserve(2 * cBucketFactor * sum);
  for (int i = 0; i < size; ++i) {
    if (groups[i].size != 0) {
      BuildBucket(table, table.buckets[i], groups[i], next, gen);
    }
  }
}

int Find(const HashTable& table, long long x) {
  const Bucket& bucket = table.buckets[Index(table.hash, x)];
  if (bucket.start == -1) {
    return -1;
  }
  int pos = bucket.start + Index(bucket.hash, x);
  int i = table.slots[pos];
  if (i == -1 || table.keys[i] != x) {
    return -1;
  }
  return i;
}

int main() {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(nullptr);

  Input input;
  int n = static_cast<int>(input.ReadNumber());
  HashTable table;
  table.keys.resize(n);
  for (long long& x : table.keys) {
    x = input.ReadNumber();
  }
  Build(table);

  std::vector<char> active(n, '0');
  int q = static_cast<int>(input.ReadNumber());
  std::string ans;
  ans.reserve(q);
  for (int i = 0; i < q; ++i) {
    char type = input.Next();
    long long x = input.ReadNumber();
    int id = Find(table, x);
    if (type == '?') {
      ans.push_back(id == -1 ? '0' : active[id]);
    } else if (id != -1) {
      active[id] = type == '+' ? '1' : '0';
    }
  }
  std::cout << ans << '\n';
}
