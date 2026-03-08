#include <bits/stdc++.h>
using namespace std;

#include "../tools.hpp"

class Solution {
public:
    int search(vector<int>& nums, int target) {
        int left = 0;
        int right = nums.size();
        int middle;
        while (left < right) {
            middle = left + (right - left) / 2;
            if (nums[middle] == target) {
                return middle;
            }
            else if (nums[middle] > target) {
                right = middle;
            }
            else if (nums[middle] < target) {
                left = middle + 1;
            }
        }
        return -1;
    }

    int search2(vector<int>& nums, int target) {
        // v2 左闭右闭区间
        int left = 0;
        int right = nums.size() - 1;
        int middle;
        while (left <= right) {
            middle = left + (right - left) / 2;
            if (nums[middle] == target) {
                return middle;
            }
            else if (nums[middle] > target) {
                right = middle - 1;
            }
            else if (nums[middle] < target) {
                left = middle + 1;
            }
        }
        return -1;
    }
};

int main() {
    Solution s;
    vector<int> nums = {1, 2, 4, 5, 8, 9};
    for (int num : nums) {
        printn("Num:", num, "Search:", s.search2(nums, num));
    }
    printn("Num:", -1, "Search:", s.search2(nums, -1));
    printn("Num:", 10, "Search:", s.search2(nums, 10));
    return 0;
}