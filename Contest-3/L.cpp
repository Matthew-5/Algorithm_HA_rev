#include <iostream>
#include <vector>

constexpr int cclearType = 6;

struct Node {
  int value;
  int id;
};

struct Heap {
  std::vector<Node> a;
  std::vector<int> pos;
  bool is_min;
};

bool Better(const Heap& heap, int i, int j) {
  if (heap.is_min) {
    return heap.a[i].value < heap.a[j].value;
  }
  return heap.a[i].value > heap.a[j].value;
}

void Swap(Heap& heap, int i, int j) {
  Node temp = heap.a[i];
  heap.a[i] = heap.a[j];
  heap.a[j] = temp;
  heap.pos[heap.a[i].id] = i;
  heap.pos[heap.a[j].id] = j;
}

void SiftUp(Heap& heap, int i) {
  while (i > 0) {
    int parent = (i - 1) / 2;
    if (!Better(heap, i, parent)) {
      break;
    }
    Swap(heap, i, parent);
    i = parent;
  }
}

void SiftDown(Heap& heap, int i) {
  int size = static_cast<int>(heap.a.size());
  while (2 * i + 1 < size) {
    int child = 2 * i + 1;
    if (child + 1 < size && Better(heap, child + 1, child)) {
      ++child;
    }
    if (!Better(heap, child, i)) {
      break;
    }
    Swap(heap, i, child);
    i = child;
  }
}

void Insert(Heap& heap, int value, int id) {
  heap.a.push_back({value, id});
  int i = static_cast<int>(heap.a.size()) - 1;
  heap.pos[id] = i;
  SiftUp(heap, i);
}

void RemoveAt(Heap& heap, int i) {
  int last = static_cast<int>(heap.a.size()) - 1;
  Swap(heap, i, last);
  heap.pos[heap.a.back().id] = -1;
  heap.a.pop_back();
  if (i >= static_cast<int>(heap.a.size())) {
    return;
  }
  if (i > 0 && Better(heap, i, (i - 1) / 2)) {
    SiftUp(heap, i);
  } else {
    SiftDown(heap, i);
  }
}

int Extract(Heap& heap, Heap& other) {
  int value = heap.a[0].value;
  int id = heap.a[0].id;
  RemoveAt(heap, 0);
  RemoveAt(other, other.pos[id]);
  return value;
}

int main() {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int q;
  std::cin >> q;
  Heap min_heap;
  Heap max_heap;
  min_heap.is_min = true;
  max_heap.is_min = false;
  min_heap.pos.resize(q, -1);
  max_heap.pos.resize(q, -1);
  min_heap.a.reserve(q);
  max_heap.a.reserve(q);

  for (int i = 0; i < q; ++i) {
    int type;
    std::cin >> type;
    if (type == 0) {
      int value;
      std::cin >> value;
      Insert(min_heap, value, i);
      Insert(max_heap, value, i);
      std::cout << "ok\n";
    } else if (type == 5) {
      std::cout << min_heap.a.size() << '\n';
    } else if (type == cclearType) {
      min_heap.a.clear();
      max_heap.a.clear();
      std::cout << "ok\n";
    } else if (min_heap.a.empty()) {
      std::cout << "error\n";
    } else if (type == 1) {
      std::cout << Extract(min_heap, max_heap) << '\n';
    } else if (type == 2) {
      std::cout << min_heap.a[0].value << '\n';
    } else if (type == 3) {
      std::cout << Extract(max_heap, min_heap) << '\n';
    } else if (type == 4) {
      std::cout << max_heap.a[0].value << '\n';
    }
  }
}
