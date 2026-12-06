// https://leetcode.com/problems/two-sum/
#include "lc.hpp"

class Solution {
public:
    vector<int> twoSum(vector<int>& nums, int target) {
        unordered_map<int, int> seen;
        for (int i = 0; i < (int)nums.size(); ++i) {
            if (auto it = seen.find(target - nums[i]); it != seen.end()) return {it->second, i};
            seen[nums[i]] = i;
        }
        return {};
    }
};

int main() {
    Solution s;a
    vector<int> a{2, 7, 11, 15}, b{3, 2, 4}, c{3, 3};
    check_eq(s.twoSum(a, 9), (vector<int>{0, 1}));
    check_eq(s.twoSum(b, 6), (vector<int>{1, 2}));
    check_eq(s.twoSum(c, 6), (vector<int>{0, 1}));
    return report();
}
