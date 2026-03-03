#include <bits/stdc++.h>
using namespace std;

#include "../tools.hpp"

class Solution {
public:
    string addBinary(string a, string b) {
        string result; // 反向存储
        result.reserve(max(a.length(), b.length()) + 2); // '\0'，以及最高位的'1'
        auto iterA = a.crbegin();
        auto iterB = b.crbegin();
        bool carry = false;
        while (iterA != a.crend() && iterB != b.crend()) {
            char bitAddResult;
            if ((*iterA ^ *iterB) == 0) {
                bitAddResult = carry ? '1' : '0';
                if (*iterA == '1' && *iterB == '1') {
                    carry = true; // A、B都是'1'，进位
                }
                else {
                    carry = false;
                }
            }
            else {
                bitAddResult = carry ? '0' : '1';
                // 不改变进位标记，因为不影响下一位的进位
            }
            result += bitAddResult;
            iterA++; iterB++;
        }
        if (iterA == a.crend() && iterB == b.crend()) { // 特判
            if (carry) {
                result += '1';
            }
            reverse(result.begin(), result.end());
            return result;
        }
        auto iter = (iterA == a.crend() ? iterB : iterA);
        auto itEnd = (iterA == a.crend() ? b.crend() : a.crend());
        while (iter != itEnd) {
            if (*iter == '0') {
                result += carry ? '1' : '0';
                carry = false;
            }
            else {
                if (carry) {
                    result += '0';
                }
                else {
                    result += '1';
                    carry = false;
                }
            }
            ++iter;
        }
        if (carry) {
            result += '1';
        }
        reverse(result.begin(), result.end());
        return result;
    }
};

int main() {
    Solution s;

    cout << s.addBinary("1010", "1011") << endl;
    return 0;
}