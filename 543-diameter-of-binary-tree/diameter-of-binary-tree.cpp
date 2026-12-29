class Solution {
public:
    // Returns pair<diameter_in_edges, height_in_nodes>
    pair<int, int> diam(TreeNode* root) {
        if (root == NULL) {
            return make_pair(0, 0);
        }

        pair<int, int> leftInfo = diam(root->left);   // {leftDiam, leftHt}
        pair<int, int> rightInfo = diam(root->right); // {rightDiam, rightHt}

        // Longest path passing through current root (in edges)
        int currDiam = leftInfo.second + rightInfo.second;
        int finalDiam = max(currDiam, max(leftInfo.first, rightInfo.first));

        // Height in nodes (needed so parent's leftHt + rightHt equals edge count)
        int finalHt = max(leftInfo.second, rightInfo.second) + 1;

        return make_pair(finalDiam, finalHt);
    }

    int diameterOfBinaryTree(TreeNode* root) {
        return diam(root).first;
    }
};