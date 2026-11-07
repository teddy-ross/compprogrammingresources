unordered_map<TreeNode*, TreeNode*> parent;
queue<TreeNode*> q;
q.push(root);
parent[root] = nullptr;

while (!q.empty()) {
    TreeNode* node = q.front(); q.pop();
    if (node->left)  { parent[node->left]  = node; q.push(node->left); }
    if (node->right) { parent[node->right] = node; q.push(node->right); }
}
