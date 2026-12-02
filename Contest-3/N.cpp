#include <iostream>
#include <map>
#include <set>
#include <vector>

struct Block {
  long long left;
  long long right;
};

long long Size(const Block& block) { return block.right - block.left + 1; }

struct BySize {
  bool operator()(const Block& a, const Block& b) const {
    if (Size(a) != Size(b)) {
      return Size(a) > Size(b);
    }
    return a.left < b.left;
  }
};

struct Allocator {
  std::map<long long, long long> by_left;
  std::set<Block, BySize> by_size;
};

void AddFree(Allocator& allocator, Block block) {
  allocator.by_left[block.left] = block.right;
  allocator.by_size.insert(block);
}

void EraseFree(Allocator& allocator, Block block) {
  allocator.by_left.erase(block.left);
  allocator.by_size.erase(block);
}

long long Allocate(Allocator& allocator, long long size) {
  if (allocator.by_size.empty() || Size(*allocator.by_size.begin()) < size) {
    return -1;
  }

  Block block = *allocator.by_size.begin();
  EraseFree(allocator, block);
  if (Size(block) > size) {
    AddFree(allocator, {block.left + size, block.right});
  }
  return block.left;
}

void Deallocate(Allocator& allocator, Block block) {
  auto it = allocator.by_left.lower_bound(block.left);
  if (it != allocator.by_left.begin()) {
    auto prev = it;
    --prev;
    if (prev->second + 1 == block.left) {
      Block left{prev->first, prev->second};
      EraseFree(allocator, left);
      block.left = left.left;
    }
  }

  it = allocator.by_left.lower_bound(block.left);
  if (it != allocator.by_left.end() && block.right + 1 == it->first) {
    Block right{it->first, it->second};
    EraseFree(allocator, right);
    block.right = right.right;
  }
  AddFree(allocator, block);
}

int main() {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(nullptr);

  long long n;
  int q;
  std::cin >> n >> q;
  Allocator allocator;
  AddFree(allocator, {1, n});
  std::vector<Block> allocated(q + 1);

  for (int i = 1; i <= q; ++i) {
    long long k;
    std::cin >> k;
    if (k > 0) {
      long long left = Allocate(allocator, k);
      if (left != -1) {
        allocated[i] = {left, left + k - 1};
      }
      std::cout << left << '\n';
    } else {
      int j = static_cast<int>(-k);
      if (allocated[j].left != 0) {
        Deallocate(allocator, allocated[j]);
        allocated[j] = {0, 0};
      }
    }
  }
}
