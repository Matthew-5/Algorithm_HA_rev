#include <iostream>
#include <vector>

const int cmod = 10004321;
const int cmulPrev = 123;
const int cmulBefore = 45;
const int cbyteBits = 8;
const int cbyteValues = 256;

int main() {
  int n;
  int k;
  int a0;
  int a1;
  std::cin >> n >> k >> a0 >> a1;

  std::vector<int> a(n);
  a[0] = a0;
  if (n > 1) {
    a[1] = a1;
  }
  for (int i = 2; i < n; ++i) {
    long long value = static_cast<long long>(a[i - 1]) * cmulPrev +
                      static_cast<long long>(a[i - 2]) * cmulBefore;
    a[i] = value % cmod;
  }

  int prefix = 0;
  for (int shift = 2 * cbyteBits; shift >= 0; shift -= cbyteBits) {
    std::vector<int> count(cbyteValues);
    for (int i = 0; i < n; ++i) {
      if ((a[i] >> (shift + cbyteBits)) == prefix) {
        int digit = (a[i] >> shift) & (cbyteValues - 1);
        ++count[digit];
      }
    }

    for (int digit = 0; digit < cbyteValues; ++digit) {
      if (k > count[digit]) {
        k -= count[digit];
      } else {
        prefix = prefix * cbyteValues + digit;
        break;
      }
    }
  }

  std::cout << prefix << "\n";
}
