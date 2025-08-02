#include <iostream>
#include <vector>
#include <algorithm>
#include <set>
#include <map>
#include <unordered_map>
#include <queue>
#include <stack>
#include <string>
#include <unordered_set>
#include <set>
#include <cassert>

int main() {
    int t;
    std::cin >> t;
    while (t--) {
        int x, y;
        std::cin >> x >> y;
        int xpow = 0;
        int ypow = 0;
        while (x != y) {
            if (x > y) {
                xpow += 1;
                x /= 2;
            }
            else {
                ypow += 1;
                y /= 2;
            }
        }
        
    }
}