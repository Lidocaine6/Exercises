#include <bits/stdc++.h>
using namespace std;

#include "../tools.hpp"

class Solution {
public:
    int concatenatedBinary(int n) {
        constexpr int mod = 1e9 + 7;
        long long result = 0;
        for (int i = 1; i <= n; i++) {
            int current = i;
            int len = 0;
            long long term = 0;
            while (current > 0) {
                term += (current & 1) << len;
                len++;
                current >>= 1;
            }
            result <<= len;
            result += term;
            result %= mod;
        }
        return result;
    }
};

int main() {
    Solution s;

    cout << s.concatenatedBinary(12) << endl;
    return 0;
}