#include <algorithm>
#include <cstddef>
#include <memory>
#include <print>
#include <queue>
#include <random>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

using std::print;
using std::println;
using std::string;
using std::unordered_map;
using std::unordered_set;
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

    static void append_preorder(
        BinaryTreeNode<T> const *node,
        vector<T> &values
    ) {
        if (node == nullptr) {
            return;
        }

        values.push_back(node->value);
        append_preorder(node->left_child.get(), values);
        append_preorder(node->right_child.get(), values);
    }

    static void append_inorder(
        BinaryTreeNode<T> const *node,
        vector<T> &values
    ) {
        if (node == nullptr) {
            return;
        }

        append_inorder(node->left_child.get(), values);
        values.push_back(node->value);
        append_inorder(node->right_child.get(), values);
    }

    static void append_postorder(
        BinaryTreeNode<T> const *node,
        vector<T> &values
    ) {
        if (node == nullptr) {
            return;
        }

        append_postorder(node->left_child.get(), values);
        append_postorder(node->right_child.get(), values);
        values.push_back(node->value);
    }

    static void append_leaves(
        BinaryTreeNode<T> const *node,
        vector<T> &values
    ) {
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

    static bool are_mirrors(
        BinaryTreeNode<T> const *left,
        BinaryTreeNode<T> const *right
    ) {
        if (left == nullptr || right == nullptr) {
            return left == right;
        }

        return left->value == right->value &&
               are_mirrors(left->left_child.get(), right->right_child.get()) &&
               are_mirrors(left->right_child.get(), right->left_child.get());
    }

    bool has_duplicates_core(std::unordered_set<T> &values) const {
        if (!values.insert(value).second) {
            return true;
        }

        if (left_child != nullptr && left_child->has_duplicates_core(values)) {
            return true;
        }

        if (right_child != nullptr &&
            right_child->has_duplicates_core(values)) {
            return true;
        }

        return false;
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

    size_t count_nodes() const {
        return 1 + (left_child ? left_child->count_nodes() : 0) +
               (right_child ? right_child->count_nodes() : 0);
    }

    size_t height() const {
        return 1 + std::max(
                       left_child ? left_child->height() : 0,
                       right_child ? right_child->height() : 0
                   );
    }

    size_t count_leaves() const {
        if (is_leaf()) {
            return 1;
        }

        return (left_child ? left_child->count_leaves() : 0) +
               (right_child ? right_child->count_leaves() : 0);
    }

    size_t count_value(T const &target) const {
        return static_cast<size_t>(value == target) +
               (left_child ? left_child->count_value(target) : 0) +
               (right_child ? right_child->count_value(target) : 0);
    }

    T sum() const {
        return value + (left_child ? left_child->sum() : T{}) +
               (right_child ? right_child->sum() : T{});
    }

    T product_of_multiples_of_3() const {
        T product =
            (left_child ? left_child->product_of_multiples_of_3() : 1) *
            (right_child ? right_child->product_of_multiples_of_3() : 1);

        return value % 3 == 0 ? value * product : product;
    }

    T const &max_value() const {
        T const *maximum = &value;

        if (left_child != nullptr && *maximum < left_child->max_value()) {
            maximum = &left_child->max_value();
        }

        if (right_child != nullptr && *maximum < right_child->max_value()) {
            maximum = &right_child->max_value();
        }

        return *maximum;
    }

    bool is_symmetric() const {
        return are_mirrors(left_child.get(), right_child.get());
    }

    bool is_bst() const {
        auto check = [](auto &&self,
                        BinaryTreeNode<T> const *node,
                        T const *lower,
                        bool lower_inclusive,
                        T const *upper,
                        bool upper_inclusive) -> bool {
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

            return self(
                       self,
                       node->left_child.get(),
                       lower,
                       lower_inclusive,
                       &node->value,
                       true
                   ) &&
                   self(
                       self,
                       node->right_child.get(),
                       &node->value,
                       false,
                       upper,
                       upper_inclusive
                   );
        };
        return check(check, this, nullptr, false, nullptr, false);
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

    T sum_at_odd_levels(size_t level = 1) const {
        return (level % 2 == 1 ? value : T{}) +
               (left_child ? left_child->sum_at_odd_levels(level + 1) : T{}) +
               (right_child ? right_child->sum_at_odd_levels(level + 1) : T{});
    }

    std::vector<T> left_ne_right() const {
        std::vector<T> result;

        size_t left_count = left_child ? left_child->count_nodes() : 0;
        size_t right_count = right_child ? right_child->count_nodes() : 0;

        if (left_count != right_count) {
            result.push_back(value);
        }

        if (left_child) {
            auto left_result = left_child->left_ne_right();
            result.insert(result.end(), left_result.begin(), left_result.end());
        }

        if (right_child) {
            auto right_result = right_child->left_ne_right();
            result.insert(
                result.end(), right_result.begin(), right_result.end()
            );
        }
        return result;
    }

    std::vector<T> height_left_ne_right() const {
        std::vector<T> result;

        size_t left_height = left_child ? left_child->height() : 0;
        size_t right_height = right_child ? right_child->height() : 0;

        if (left_height != right_height) {
            result.push_back(value);
        }

        if (left_child) {
            auto left_result = left_child->height_left_ne_right();
            result.insert(result.end(), left_result.begin(), left_result.end());
        }

        if (right_child) {
            auto right_result = right_child->height_left_ne_right();
            result.insert(
                result.end(), right_result.begin(), right_result.end()
            );
        }
        return result;
    }

    void print_tree(size_t depth = 0) const {
        if (right_child != nullptr) {
            right_child->print_tree(depth + 1);
        }

        println("{}{}", string(depth * 4, ' '), value);

        if (left_child != nullptr) {
            left_child->print_tree(depth + 1);
        }
    }

    bool has_duplicates() const {
        unordered_set<T> values;
        return has_duplicates_core(values);
    }

    size_t max_frequency() const {
        unordered_map<T, size_t> frequencies;
        size_t max_count = 0;

        for (const T &current : preorder()) {
            frequencies[current] += 1;
            size_t count = frequencies[current];
            max_count = std::max(max_count, count);
        }

        return max_count;
    }
};

int main() {
    // построение бинарного дерева
    std::random_device rd;
    std::uniform_int_distribution<int> dist(FLOOR, CEILING);

    BinaryTreeNode<int> bin_tree(dist(rd));
    for (size_t i = 0; i < NODE_AMOUNT - 1; i++) {
        bin_tree.insert(dist(rd));
    }
    // построение бинарного дерева
    println(
        "1. Построено бинарное дерево."
        "\n"
    );
    bin_tree.print_tree();
    println();

    println("2. Сумма элементов: {}", bin_tree.sum());
    println(
        "3. Произведение эл-тов, кратных 3: {}",
        bin_tree.product_of_multiples_of_3()
    );
    println(
        "4. Вершины, у которых количество потомков в левом поддереве "
        "не равно количеству потомков в правом поддереве: {}",
        bin_tree.left_ne_right()
    );
    println(
        "5. Вершины, для которых высота левого поддерева "
        "не равна высоте правого поддерева: {}",
        bin_tree.height_left_ne_right()
    );
    println(
        "6. Количество вхождений элемента {}: {}",
        X_VALUE,
        bin_tree.count_value(X_VALUE)
    );
    auto mv = bin_tree.max_value();
    println("7.1. Максимальный элемент: {}", mv);
    println(
        "7.2. Количество повторений максимального элемента: {}",
        bin_tree.count_value(mv)
    );
    println("8. Есть дубли: {}", bin_tree.has_duplicates());
    println(
        "9. Максимальное количество одинаковых элементов: {}",
        bin_tree.max_frequency()
    );
    println("10. Является симметричным: {}", bin_tree.is_symmetric());
    println("11. Является деревом поиска: {}", bin_tree.is_bst());
}
