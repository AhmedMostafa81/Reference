#include <bitset>
#include <iostream>

template <size_t N>
void solve(size_t n) {
    std::bitset<N> bits;
    // put your code here
}

int main() {
    size_t n;
    std::cin >> n;

    if (n <= 100)       solve<100>(n);
    else if (n <= 1000) solve<1000>(n);
    else                solve<100000>(n);
}
