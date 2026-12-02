#include <iostream>
#include <string>
#include <vector>

struct Node {
  long long value;
  int id;
};

struct Heap {
  std::vector<Node> a;
  std::vector<int> pos;
};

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
    if (heap.a[parent].value <= heap.a[i].value) {
      break;
    }
    Swap(heap, parent, i);
    i = parent;
  }
}

void SiftDown(Heap& heap, int i) {
  int size = static_cast<int>(heap.a.size());
  while (2 * i + 1 < size) {
    int child = 2 * i + 1;
    if (child + 1 < size && heap.a[child + 1].value < heap.a[child].value) {
      ++child;
    }
    if (heap.a[i].value <= heap.a[child].value) {
      break;
    }
    Swap(heap, i, child);
    i = child;
  }
}

void Insert(Heap& heap, long long x, int id) {
  heap.a.push_back({x, id});
  int i = static_cast<int>(heap.a.size()) - 1;
  heap.pos[id] = i;
  SiftUp(heap, i);
}

void ExtractMin(Heap& heap) {
  int last = static_cast<int>(heap.a.size()) - 1;
  Swap(heap, 0, last);
  heap.pos[heap.a.back().id] = -1;
  heap.a.pop_back();
  if (!heap.a.empty()) {
    SiftDown(heap, 0);
  }
}

void DecreaseKey(Heap& heap, int id, long long delta) {
  int i = heap.pos[id];
  heap.a[i].value -= delta;
  SiftUp(heap, i);
}

int main() {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int q;
  std::cin >> q;
  Heap heap;
  heap.a.reserve(q);
  heap.pos.resize(q + 1, -1);

  for (int i = 1; i <= q; ++i) {
    std::string cmd;
    std::cin >> cmd;
    if (cmd == "insert") {
      long long x;
      std::cin >> x;
      Insert(heap, x, i);
    } else if (cmd == "getMin") {
      std::cout << heap.a[0].value << '\n';
    } else if (cmd == "extractMin") {
      ExtractMin(heap);
    } else if (cmd == "decreaseKey") {
      int id;
      long long delta;
      std::cin >> id >> delta;
      DecreaseKey(heap, id, delta);
    }
  }
}
