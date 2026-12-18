#include <algorithm>
#include <cstddef>
#include <iostream>
#include <memory>
#include <print>
#include <queue>
#include <random>
#include <type_traits>
#include <vector>

using std::println;
using std::vector;

constexpr size_t NODE_AMOUNT = 35;
constexpr int FLOOR = -15;
constexpr int CEILING = 78;
constexpr int X_VALUE = 45;

template <typename T> class BinaryTreeNode {
  private:
    T value;
    BinaryTreeNode<T> *parent = nullptr;

    std::unique_ptr<BinaryTreeNode<T>> left_child;
    std::unique_ptr<BinaryTreeNode<T>> right_child;

    BinaryTreeNode<T>(T value, BinaryTreeNode<T> *parent)
        : value(value), parent(parent) {}

    static size_t count_nodes_impl(BinaryTreeNode<T> const *node) {
        if (node == nullptr) {
            return 0;
        }

        return 1 + count_nodes_impl(node->left_child.get()) +
               count_nodes_impl(node->right_child.get());
    }

    static size_t height_impl(BinaryTreeNode<T> const *node) {
        if (node == nullptr) {
            return 0;
        }

        return 1 + std::max(height_impl(node->left_child.get()),
                            height_impl(node->right_child.get()));
    }

    static void append_preorder(BinaryTreeNode<T> const *node,
                                vector<T> &values) {
        if (node == nullptr) {
            return;
        }

        values.push_back(node->value);
        append_preorder(node->left_child.get(), values);
        append_preorder(node->right_child.get(), values);
    }

    static void append_inorder(BinaryTreeNode<T> const *node,
                               vector<T> &values) {
        if (node == nullptr) {
            return;
        }

        append_inorder(node->left_child.get(), values);
        values.push_back(node->value);
        append_inorder(node->right_child.get(), values);
    }

    static void append_postorder(BinaryTreeNode<T> const *node,
                                 vector<T> &values) {
        if (node == nullptr) {
            return;
        }

        append_postorder(node->left_child.get(), values);
        append_postorder(node->right_child.get(), values);
        values.push_back(node->value);
    }

    static size_t count_value_impl(BinaryTreeNode<T> const *node,
                                   T const &target) {
        if (node == nullptr) {
            return 0;
        }

        return static_cast<size_t>(node->value == target) +
               count_value_impl(node->left_child.get(), target) +
               count_value_impl(node->right_child.get(), target);
    }

    static size_t count_leaves_impl(BinaryTreeNode<T> const *node) {
        if (node == nullptr) {
            return 0;
        }

        if (node->is_leaf()) {
            return 1;
        }

        return count_leaves_impl(node->left_child.get()) +
               count_leaves_impl(node->right_child.get());
    }

    static void append_leaves(BinaryTreeNode<T> const *node,
                              vector<T> &values) {
        if (node == nullptr) {
            return;
        }

        if (node->is_leaf()) {
            values.push_back(node->value);
            return;
        }

        append_leaves(node->left_child.get(), values);
        append_leaves(node->right_child.get(), values);
    }

    static bool are_mirrors(BinaryTreeNode<T> const *left,
                            BinaryTreeNode<T> const *right) {
        if (left == nullptr || right == nullptr) {
            return left == right;
        }

        return left->value == right->value &&
               are_mirrors(left->left_child.get(), right->right_child.get()) &&
               are_mirrors(left->right_child.get(), right->left_child.get());
    }

    // The lower and upper bounds are independently inclusive/exclusive.
    // This matches insert(): equal keys are placed in the left subtree.
    static bool is_bst_impl(BinaryTreeNode<T> const *node, T const *lower,
                            bool lower_inclusive, T const *upper,
                            bool upper_inclusive) {
        if (node == nullptr) {
            return true;
        }

        if (lower != nullptr &&
            (node->value < *lower ||
             (!lower_inclusive && !(*lower < node->value)))) {
            return false;
        }

        if (upper != nullptr &&
            (*upper < node->value ||
             (!upper_inclusive && !(node->value < *upper)))) {
            return false;
        }

        return is_bst_impl(node->left_child.get(), lower, lower_inclusive,
                           &node->value, true) &&
               is_bst_impl(node->right_child.get(), &node->value, false,
                           upper, upper_inclusive);
    }

    static T sum_impl(BinaryTreeNode<T> const *node) {
        if (node == nullptr) {
            return T{};
        }

        return node->value + sum_impl(node->left_child.get()) +
               sum_impl(node->right_child.get());
    }

    static T product_of_multiples_of_3_impl(BinaryTreeNode<T> const *node) {
        if (node == nullptr) {
            return T{1};
        }

        T product = product_of_multiples_of_3_impl(node->left_child.get()) *
                    product_of_multiples_of_3_impl(node->right_child.get());

        if (node->value % 3 == 0) {
            product *= node->value;
        }

        return product;
    }

    static T sum_at_odd_levels_impl(BinaryTreeNode<T> const *node,
                                    size_t level) {
        if (node == nullptr) {
            return T{};
        }

        T result = level % 2 == 1 ? node->value : T{};
        return result + sum_at_odd_levels_impl(node->left_child.get(), level + 1) +
               sum_at_odd_levels_impl(node->right_child.get(), level + 1);
    }

  public:
    explicit BinaryTreeNode(T value) : value(value) {}

    BinaryTreeNode(BinaryTreeNode const &) = delete;
    BinaryTreeNode &operator=(BinaryTreeNode const &) = delete;
    BinaryTreeNode(BinaryTreeNode &&) = delete;
    BinaryTreeNode &operator=(BinaryTreeNode &&) = delete;

    T const &get_value() const { return value; }

    BinaryTreeNode<T> *get_parent() const { return parent; }
    BinaryTreeNode<T> *get_left_child() const { return left_child.get(); }
    BinaryTreeNode<T> *get_right_child() const { return right_child.get(); }

    bool is_leaf() const {
        return left_child == nullptr && right_child == nullptr;
    }

    void insert(T new_value) {
        if (new_value <= value) {
            if (left_child != nullptr) {
                left_child->insert(new_value);
            } else {
                left_child.reset(new BinaryTreeNode<T>(new_value, this));
            }
        } else {
            if (right_child != nullptr) {
                right_child->insert(new_value);
            } else {
                right_child.reset(new BinaryTreeNode<T>(new_value, this));
            }
        }
    }

    // Height is measured in nodes: a leaf has height 1.
    size_t count_nodes() const { return count_nodes_impl(this); }
    size_t height() const { return height_impl(this); }
    size_t count_leaves() const { return count_leaves_impl(this); }

    size_t count_value(T const &target) const {
        return count_value_impl(this, target);
    }

    T sum() const requires std::is_arithmetic_v<T> {
        return sum_impl(this);
    }

    // Returns 1 when the tree contains no multiples of 3 (empty product).
    T product_of_multiples_of_3() const requires std::is_integral_v<T> {
        return product_of_multiples_of_3_impl(this);
    }

    T const &max_value() const {
        T const *maximum = &value;

        if (left_child != nullptr &&
            *maximum < left_child->max_value()) {
            maximum = &left_child->max_value();
        }

        if (right_child != nullptr &&
            *maximum < right_child->max_value()) {
            maximum = &right_child->max_value();
        }

        return *maximum;
    }

    size_t max_frequency() const {
        vector<T> values = preorder();
        std::sort(values.begin(), values.end());

        size_t maximum = 0;
        size_t current_frequency = 0;
        T const *previous = nullptr;

        for (T const &item : values) {
            if (previous != nullptr && item == *previous) {
                ++current_frequency;
            } else {
                current_frequency = 1;
                previous = &item;
            }

            maximum = std::max(maximum, current_frequency);
        }

        return maximum;
    }

    bool is_symmetric() const {
        return are_mirrors(left_child.get(), right_child.get());
    }

    bool is_bst() const {
        return is_bst_impl(this, nullptr, false, nullptr, false);
    }

    vector<T> get_leaf_values() const {
        vector<T> values;
        append_leaves(this, values);
        return values;
    }

    vector<T> preorder() const {
        vector<T> values;
        values.reserve(count_nodes());
        append_preorder(this, values);
        return values;
    }

    vector<T> inorder() const {
        vector<T> values;
        values.reserve(count_nodes());
        append_inorder(this, values);
        return values;
    }

    vector<T> postorder() const {
        vector<T> values;
        values.reserve(count_nodes());
        append_postorder(this, values);
        return values;
    }

    // For a BST, inorder traversal returns the values in sorted order.
    vector<T> get_sorted_values() const { return inorder(); }

    vector<T> level_maximums() const {
        vector<T> maximums;
        std::queue<BinaryTreeNode<T> const *> nodes;
        nodes.push(this);

        while (!nodes.empty()) {
            size_t level_size = nodes.size();
            T maximum = nodes.front()->value;

            for (size_t i = 0; i < level_size; ++i) {
                BinaryTreeNode<T> const *node = nodes.front();
                nodes.pop();

                if (maximum < node->value) {
                    maximum = node->value;
                }

                if (node->left_child != nullptr) {
                    nodes.push(node->left_child.get());
                }

                if (node->right_child != nullptr) {
                    nodes.push(node->right_child.get());
                }
            }

            maximums.push_back(maximum);
        }

        return maximums;
    }

    // Levels are 1-based, so the root belongs to level 1.
    T sum_at_odd_levels() const requires std::is_arithmetic_v<T> {
        return sum_at_odd_levels_impl(this, 1);
    }
};

template <typename T> class BinaryTree {
  private:
    std::unique_ptr<BinaryTreeNode<T>> root;

  public:
    BinaryTree() = default;
    explicit BinaryTree(T root_value)
        : root(std::make_unique<BinaryTreeNode<T>>(root_value)) {}

    BinaryTree(BinaryTree const &) = delete;
    BinaryTree &operator=(BinaryTree const &) = delete;
    BinaryTree(BinaryTree &&) noexcept = default;
    BinaryTree &operator=(BinaryTree &&) noexcept = default;

    bool empty() const { return root == nullptr; }

    BinaryTreeNode<T> *get_root() { return root.get(); }
    BinaryTreeNode<T> const *get_root() const { return root.get(); }

    void insert(T new_value) {
        if (root == nullptr) {
            root = std::make_unique<BinaryTreeNode<T>>(new_value);
        } else {
            root->insert(new_value);
        }
    }

    size_t count_nodes() const {
        return root == nullptr ? 0 : root->count_nodes();
    }

    // Height is measured in nodes; an empty tree has height 0.
    size_t height() const {
        return root == nullptr ? 0 : root->height();
    }

    bool is_bst() const { return root == nullptr || root->is_bst(); }

    vector<T> preorder() const {
        return root == nullptr ? vector<T>{} : root->preorder();
    }

    vector<T> inorder() const {
        return root == nullptr ? vector<T>{} : root->inorder();
    }

    vector<T> postorder() const {
        return root == nullptr ? vector<T>{} : root->postorder();
    }
};

int main() {
    std::random_device rd;
    std::uniform_int_distribution<int> dist(FLOOR, CEILING);

    BinaryTree<int> tree;
    for (size_t i = 0; i < NODE_AMOUNT; i++) {
        tree.insert(dist(rd));
    }

    println("{}", tree.inorder());
}
