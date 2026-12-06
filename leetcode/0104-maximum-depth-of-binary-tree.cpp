// https://leetcode.com/problems/maximum-depth-of-binary-tree/
#include "lc.hpp"

class Solution {
public:
    int maxDepth(TreeNode* root) {
        return root ? 1 + max(maxDepth(root->left), maxDepth(root->right)) : 0;
    }
};

int main() {
    Solution s;
    check_eq(s.maxDepth(make_tree({3, 9, 20, null, null, 15, 7})), 3);
    check_eq(s.maxDepth(make_tree({1, null, 2})), 2);
    check_eq(s.maxDepth(make_tree({})), 0);
    check_eq(to_level_order(make_tree({1, null, 2, 3})), (vector<optional<int>>{1, null, 2, 3}));
    check_eq(to_vector(make_list({1, 2, 3})), (vector<int>{1, 2, 3}));
    return report();
}
