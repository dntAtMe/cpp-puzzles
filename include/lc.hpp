#pragma once
// LeetCode's standard node types plus builders matching its "[1,2,null,3]" notation.

#include "common.hpp"

struct ListNode {
    int val;
    ListNode* next;
    ListNode() : val(0), next(nullptr) {}
    ListNode(int x) : val(x), next(nullptr) {}
    ListNode(int x, ListNode* next) : val(x), next(next) {}
};

struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;
    TreeNode() : val(0), left(nullptr), right(nullptr) {}
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
    TreeNode(int x, TreeNode* left, TreeNode* right) : val(x), left(left), right(right) {}
};

constexpr optional<int> null = nullopt;

// Nodes are leaked on purpose: test executables are short-lived.
inline ListNode* make_list(const vector<int>& vals) {
    ListNode dummy;
    ListNode* tail = &dummy;
    for (int v : vals) tail = tail->next = new ListNode(v);
    return dummy.next;
}

inline vector<int> to_vector(const ListNode* head) {
    vector<int> out;
    for (; head; head = head->next) out.push_back(head->val);
    return out;
}

// Level-order, e.g. make_tree({1, null, 2, 3}).
inline TreeNode* make_tree(const vector<optional<int>>& vals) {
    if (vals.empty() || !vals[0]) return nullptr;
    auto* root = new TreeNode(*vals[0]);
    queue<TreeNode*> q;
    q.push(root);
    size_t i = 1;
    while (!q.empty() && i < vals.size()) {
        TreeNode* node = q.front();
        q.pop();
        if (i < vals.size() && vals[i]) q.push(node->left = new TreeNode(*vals[i]));
        ++i;
        if (i < vals.size() && vals[i]) q.push(node->right = new TreeNode(*vals[i]));
        ++i;
    }
    return root;
}

// Inverse of make_tree, trailing nulls trimmed like LeetCode prints them.
inline vector<optional<int>> to_level_order(const TreeNode* root) {
    vector<optional<int>> out;
    queue<const TreeNode*> q;
    q.push(root);
    while (!q.empty()) {
        const TreeNode* node = q.front();
        q.pop();
        if (!node) {
            out.push_back(nullopt);
            continue;
        }
        out.push_back(node->val);
        q.push(node->left);
        q.push(node->right);
    }
    while (!out.empty() && !out.back()) out.pop_back();
    return out;
}
