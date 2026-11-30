// tree.cpp
#include <iostream>
#include <queue>
#include <stack>

struct Node
{
    int value;
    Node *left;
    Node *right;
};
// 功能函数
void preorder(const Node *n) // 前序
{
    if (n == nullptr)
        return;
    std::cout << n->value << ' ';
    preorder(n->left);
    preorder(n->right);
}
void inorder(const Node *n) // 中序
{
    if (n == nullptr)
        return;
    inorder(n->left);
    std::cout << n->value << ' ';
    inorder(n->right);
}
void postorder(const Node *n) // 后序
{
    if (n == nullptr)
        return;
    postorder(n->left);
    postorder(n->right);
    std::cout << n->value << ' ';
}
void destroy(Node *n)
{
    if (n == nullptr)
        return;
    destroy(n->left);
    destroy(n->right);
    delete n;
}

void level_order(const Node *root) // 层序
{
    if (root == nullptr)
        return;

    std::queue<const Node *> q; // 创建队列
    q.push(root);               // 放入第一层根

    while (!q.empty())
    {
        std::size_t level_size = q.size();
        for (std::size_t i = 0; i < level_size; ++i) // 一行行打印和加入下一行孩子
        {
            // 把前面的提出来
            const Node *cur = q.front();
            q.pop();
            // 列值
            std::cout << cur->value << ' ';
            // 把左右孩子加入队列
            if (cur->left != nullptr)
                q.push(cur->left);
            if (cur->right != nullptr)
                q.push(cur->right);
        }
        // 一行打印结束加回车
        std::cout << '\n';
    }
}
void preorder_iter(const Node *root) // 迭代版前序
{
    if (root == nullptr)
        return;

    std::stack<const Node *> st;
    st.push(root);

    while (!st.empty())
    {
        const Node *cur = st.top();
        st.pop();

        std::cout << cur->value << ' ';

        if (cur->right != nullptr)
            st.push(cur->right);
        if (cur->left != nullptr) // 前序左先出，所以左后压
            st.push(cur->left);
    }
}

// getter
int height(const Node *n)
{
    if (n == nullptr)
        return 0;

    int lh = height(n->left);
    int rh = height(n->right);

    return 1 + (lh > rh ? lh : rh);
}
int count(const Node *n)
{
    if (n == nullptr)
        return 0;

    return 1 + count(n->left) + count(n->right);
}
int count_leaves(const Node *n)
{
    if (n == nullptr)
        return 0;

    if (n->left == nullptr && n->right == nullptr)
        return 1;

    return count_leaves(n->left) + count_leaves(n->right);
}
// 快速创建树结构
Node *build_demo()
{
    Node *n4 = new Node{4, nullptr, nullptr};
    Node *n5 = new Node{5, nullptr, nullptr};
    Node *n6 = new Node{6, nullptr, nullptr};
    Node *n2 = new Node{2, n4, n5};
    Node *n3 = new Node{3, nullptr, n6};
    Node *n1 = new Node{1, n2, n3};
    return n1;
}

int main()
{
    Node *a = build_demo();

    std::cout << "前序: ";
    preorder(a);
    std::cout << '\n';

    std::cout << "前序（迭代）: ";
    preorder_iter(a);
    std::cout << '\n';

    std::cout << "中序: ";
    inorder(a);
    std::cout << '\n';

    std::cout << "后序: ";
    postorder(a);
    std::cout << '\n';

    std::cout << "层序: ";
    std::cout << '\n';
    level_order(a);
    std::cout << '\n';

    std::cout << "高度: " << height(a) << '\n';
    std::cout << "节点数: " << count(a) << '\n';
    std::cout << "叶子数: " << count_leaves(a) << '\n';

    destroy(a);
}
