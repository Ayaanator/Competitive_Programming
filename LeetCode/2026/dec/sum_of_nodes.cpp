// https://leetcode.com/problems/sum-of-nodes-with-even-valued-grandparent/

class Solution {
public:
    int bfs(int level, int p, int gp, int sum, TreeNode* n) {
        if(!n) return 0;
        else {
          int s = level > 1 && gp % 2 == 0 ? n->val : 0;
          return bfs(level + 1, n->val, p, sum, n->left)
              + bfs(level + 1, n->val, p, sum, n->right) + s;
        }
    }

    int sumEvenGrandparent(TreeNode* root) {
      return bfs(0, root->val, -1, 0, root);
    }
};