#include <algorithm>
#include <bits/types/sigset_t.h>
#include <cstddef>
#include <memory>
#include <print>
#include <queue>
#include <random>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

#include "red_black_tree.hpp"

using std::print;
using std::println;
using std::string;
using std::unordered_map;
using std::unordered_set;
using std::vector;
using std::unique_ptr;

constexpr size_t NODE_AMOUNT = 35;
constexpr int FLOOR = -15;
constexpr int CEILING = 78;
constexpr int X_VALUE = 45;
constexpr size_t BIN_PLUS_TREE_M = 12;

template <typename T> class BinaryTreeNode {
  private:
    T value;
    BinaryTreeNode<T> *parent = nullptr;

    unique_ptr<BinaryTreeNode<T>> left_child;
    unique_ptr<BinaryTreeNode<T>> right_child;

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

    bool is_bst_core(const T *min_value, const T *max_value) const {
        if (min_value != nullptr && value <= *min_value) {
            return false;
        }

        if (max_value != nullptr && value > *max_value) {
            return false;
        }

        return (left_child == nullptr ||
                left_child->is_bst_core(min_value, &value)) &&
               (right_child == nullptr ||
                right_child->is_bst_core(&value, max_value));
    }

    static unique_ptr<BinaryTreeNode<T>> build_ideal_core(
        const vector<T> &values,
        size_t begin,
        size_t end,
        BinaryTreeNode<T> *parent
    ) {
        if (begin >= end) {
            return nullptr;
        }

        size_t middle = begin + (end - begin) / 2;

        auto node = unique_ptr<BinaryTreeNode<T>>(
            new BinaryTreeNode<T>(values[middle], parent)
        );

        node->left_child = build_ideal_core(values, begin, middle, node.get());

        node->right_child =
            build_ideal_core(values, middle + 1, end, node.get());

        return node;
    }

    /// собирает все листья дерева в вектор указателей
    static void append_leaf_nodes(
        BinaryTreeNode<T> const *node,
        vector<BinaryTreeNode<T> const *> &leaves
    ) {
        if (node == nullptr) {
            return;
        }

        if (node->is_leaf()) {
            leaves.push_back(node);
            return;
        }

        append_leaf_nodes(node->left_child.get(), leaves);
        append_leaf_nodes(node->right_child.get(), leaves);
    }

    static vector<T> path_between_leaves(
        BinaryTreeNode<T> const *leaf_a,
        BinaryTreeNode<T> const *leaf_b,
        size_t &length
    ) {
        vector<BinaryTreeNode<T> const *> path_a;
        vector<BinaryTreeNode<T> const *> path_b;

        for (auto node = leaf_a; node != nullptr; node = node->parent) {
            path_a.push_back(node);
        }

        for (auto node = leaf_b; node != nullptr; node = node->parent) {
            path_b.push_back(node);
        }

        size_t i = path_a.size();
        size_t j = path_b.size();

        while (i > 0 && j > 0 && path_a[i - 1] == path_b[j - 1]) {
            --i;
            --j;
        }

        length = i + j;

        vector<T> result;
        result.reserve(length + 1);

        for (size_t k = 0; k <= i; ++k) {
            result.push_back(path_a[k]->value);
        }

        for (size_t k = j; k > 0; --k) {
            result.push_back(path_b[k - 1]->value);
        }

        return result;
    }

    static size_t remove_single_child_nodes_core(
        unique_ptr<BinaryTreeNode<T>> &node,
        BinaryTreeNode<T> *parent
    ) {
        if (node == nullptr) {
            return 0;
        }

        // Сначала обрабатываем левое и правое поддеревья
        size_t removed =
            remove_single_child_nodes_core(node->left_child, node.get()) +
            remove_single_child_nodes_core(node->right_child, node.get());

        // Проверяем, есть ли только один потомок
        if ((node->left_child == nullptr) != (node->right_child == nullptr)) {

            // Получаем единственного потомка
            auto child = node->left_child != nullptr
                             ? std::move(node->left_child)
                             : std::move(node->right_child);

            // Переподключаем потомка к родителю удаляемой вершины
            child->parent = parent;

            // Ставим потомка на место удаляемой вершины
            node = std::move(child);

            ++removed;
        }

        return removed;
    }

    static unique_ptr<BinaryTreeNode<T>> clone_core(
        BinaryTreeNode<T> const *node,
        BinaryTreeNode<T> *parent
    ) {
        if (node == nullptr) {
            return nullptr;
        }

        auto copy = unique_ptr<BinaryTreeNode<T>>(
            new BinaryTreeNode<T>(node->value, parent)
        );

        copy->left_child = clone_core(node->left_child.get(), copy.get());

        copy->right_child = clone_core(node->right_child.get(), copy.get());

        return copy;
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

    bool is_bst() const { return is_bst_core(nullptr, nullptr); }

    vector<T> get_leaf_values() const {
        vector<T> values;
        append_leaves(this, values);
        return values;
    }

    /// Префиксный (прямой)
    vector<T> preorder() const {
        vector<T> values;
        values.reserve(count_nodes());
        append_preorder(this, values);
        return values;
    }

    /// Инфиксный (симметричный)
    vector<T> inorder() const {
        vector<T> values;
        values.reserve(count_nodes());
        append_inorder(this, values);
        return values;
    }

    /// Постфиксный (обратный)
    vector<T> postorder() const {
        vector<T> values;
        values.reserve(count_nodes());
        append_postorder(this, values);
        return values;
    }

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

    static unique_ptr<BinaryTreeNode<T>> from_sorted_values(
        const vector<T> &values
    ) {
        return build_ideal_core(values, 0, values.size(), nullptr);
    }

    size_t last_level_with_positive() const {
        std::queue<BinaryTreeNode<T> const *> nodes;
        nodes.push(this);

        size_t level = 1;
        size_t result = 0;

        while (!nodes.empty()) {
            size_t level_size = nodes.size();
            bool has_positive = false;

            for (size_t i = 0; i < level_size; ++i) {
                auto node = nodes.front();
                nodes.pop();

                if (node->value > 0) {
                    has_positive = true;
                }

                if (node->left_child != nullptr) {
                    nodes.push(node->left_child.get());
                }

                if (node->right_child != nullptr) {
                    nodes.push(node->right_child.get());
                }
            }

            if (has_positive) {
                result = level;
            }

            ++level;
        }

        return result;
    }

    vector<std::pair<size_t, size_t>> level_node_counts() const {
        vector<std::pair<size_t, size_t>> counts;
        std::queue<BinaryTreeNode<T> const *> nodes;
        nodes.push(this);

        while (!nodes.empty()) {
            size_t level_size = nodes.size();
            size_t internal_count = 0;
            size_t leaf_count = 0;

            for (size_t i = 0; i < level_size; ++i) {
                auto node = nodes.front();
                nodes.pop();

                if (node->is_leaf()) {
                    ++leaf_count;
                } else {
                    ++internal_count;
                }

                if (node->left_child != nullptr) {
                    nodes.push(node->left_child.get());
                }

                if (node->right_child != nullptr) {
                    nodes.push(node->right_child.get());
                }
            }

            counts.emplace_back(internal_count, leaf_count);
        }
        return counts;
    }

    struct LeafPaths {
        vector<vector<T>> minimum_paths;
        vector<vector<T>> maximum_paths;

        size_t min_length = 0;
        size_t max_length = 0;
    };

    LeafPaths min_max_paths_between_leaves() const {
        LeafPaths result;

        vector<BinaryTreeNode<T> const *> leaves;
        append_leaf_nodes(this, leaves);

        if (leaves.size() < 2) {
            return result;
        }

        bool has_paths = false;

        for (size_t i = 0; i < leaves.size(); ++i) {
            for (size_t j = i + 1; j < leaves.size(); ++j) {
                size_t length = 0;

                vector<T> path =
                    path_between_leaves(leaves[i], leaves[j], length);

                // минимальный путь
                if (!has_paths || length < result.min_length) {
                    result.min_length = length;
                    result.minimum_paths.clear();
                    result.minimum_paths.push_back(path);
                } else if (length == result.min_length) {
                    result.minimum_paths.push_back(path);
                }

                // максимальный путь
                if (!has_paths || length > result.max_length) {
                    result.max_length = length;
                    result.maximum_paths.clear();
                    result.maximum_paths.push_back(path);
                } else if (length == result.max_length) {
                    result.maximum_paths.push_back(path);
                }

                has_paths = true;
            }
        }

        return result;
    }

    size_t make_strict_binary() {
        size_t removed = remove_single_child_nodes_core(left_child, this) +
                         remove_single_child_nodes_core(right_child, this);

        if ((left_child == nullptr) != (right_child == nullptr)) {

            auto child = left_child != nullptr ? std::move(left_child)
                                               : std::move(right_child);

            value = std::move(child->value);

            left_child = std::move(child->left_child);
            right_child = std::move(child->right_child);

            if (left_child != nullptr) {
                left_child->parent = this;
            }

            if (right_child != nullptr) {
                right_child->parent = this;
            }

            removed++;
        }

        return removed;
    }

    bool is_strict_binary() const {
        bool has_left = left_child != nullptr;
        bool has_right = right_child != nullptr;

        if (has_left != has_right) {
            return false;
        }

        return (!left_child || left_child->is_strict_binary()) &&
               (!right_child || right_child->is_strict_binary());
    }

    unique_ptr<BinaryTreeNode<T>> clone() const {
        return clone_core(this, nullptr);
    }
};

void task_13(const BinaryTreeNode<int> &bin_tree) {
    vector<int> negative_values;
    vector<int> nonnegative_values;

    for (int value : bin_tree.inorder()) {
        if (value < 0) {
            negative_values.push_back(value);
        } else {
            nonnegative_values.push_back(value);
        }
    }

    auto negative_tree =
        BinaryTreeNode<int>::from_sorted_values(negative_values);

    auto nonnegative_tree =
        BinaryTreeNode<int>::from_sorted_values(nonnegative_values);

    println("13.1. Дерево отрицательных элементов:");
    if (negative_tree) {
        negative_tree->print_tree();
    } else {
        println("    Дерево пустое");
    }

    println("\n 13.2. Дерево неотрицательных элементов:");
    if (nonnegative_tree) {
        nonnegative_tree->print_tree();
    } else {
        println("    Дерево пустое");
    }
}

void find_min_paths(
    BinaryTreeNode<int> const *node,
    long long current_sum,
    vector<int> &current_path,
    long long &min_sum,
    bool &has_min,
    vector<vector<int>> &min_paths
) {
    if (node == nullptr) {
        return;
    }

    current_sum += node->get_value();
    current_path.push_back(node->get_value());

    if (node->is_leaf()) {
        if (!has_min || current_sum < min_sum) {
            min_sum = current_sum;
            has_min = true;
            min_paths.clear();
            min_paths.push_back(current_path);
        } else if (current_sum == min_sum) {
            min_paths.push_back(current_path);
        }
    } else {
        find_min_paths(
            node->get_left_child(),
            current_sum,
            current_path,
            min_sum,
            has_min,
            min_paths
        );
        find_min_paths(
            node->get_right_child(),
            current_sum,
            current_path,
            min_sum,
            has_min,
            min_paths
        );
    }

    current_path.pop_back();
}

void task_14(BinaryTreeNode<int> const &bin_tree) {
    vector<int> current_path;
    vector<vector<int>> min_paths;
    long long min_sum = 0;
    bool has_min = false;

    find_min_paths(&bin_tree, 0, current_path, min_sum, has_min, min_paths);

    println("14. Минимальная сумма пути: {}", min_sum);
    println("Пути с минимальной суммой:");

    for (auto const &path : min_paths) {
        for (size_t i = 0; i < path.size(); ++i) {
            if (i != 0) {
                print(" -> ");
            }
            print("{}", path[i]);
        }
        println();
    }
}

void print_leaf_paths(vector<vector<int>> const &paths) {
    for (auto const &path : paths) {
        print("    ");
        for (size_t i = 0; i < path.size(); ++i) {
            if (i != 0) {
                print(" -> ");
            }

            print("{}", path[i]);
        }

        println();
    }
}

void task_19(BinaryTreeNode<int> const &bin_tree) {
    auto result = bin_tree.min_max_paths_between_leaves();

    if (result.minimum_paths.empty()) {
        println("19. Недостаточно листьев для построения пути между ними.");
        return;
    }

    println("19.1. Минимальная длина пути: {} ребер", result.min_length);

    println("    Минимальные пути:");
    print_leaf_paths(result.minimum_paths);

    println("19.2. Максимальная длина пути: {} ребер", result.max_length);

    println("    Максимальные пути:");
    print_leaf_paths(result.maximum_paths);
}

class BPlusTree {
    struct Node {
        bool is_leaf;
        vector<int> keys;
        vector<size_t> frequencies;
        vector<unique_ptr<Node>> children;
        Node *next = nullptr;

        explicit Node(bool is_leaf) : is_leaf(is_leaf) {}
    };

    static constexpr size_t MAX_KEYS = BIN_PLUS_TREE_M - 1;
    static constexpr size_t MAX_CHILDREN = BIN_PLUS_TREE_M;

    unique_ptr<Node> root;

    /// Равномерно распределяет элементы по группам,
    /// не превышая заданное максимальное количество.
    static vector<size_t> make_group_sizes(
        size_t item_count,
        size_t max_items
    ) {
        size_t group_count = (item_count + max_items - 1) / max_items;
        vector<size_t> group_sizes(
            group_count,
            item_count / group_count
        );

        for (size_t i = 0; i < item_count % group_count; ++i) {
            ++group_sizes[i];
        }

        return group_sizes;
    }

    /// Возвращает минимальный ключ в поддереве.
    static int min_key(Node const *node) {
        while (!node->is_leaf) {
            node = node->children.front().get();
        }

        return node->keys.front();
    }

    static void print_node(Node const &node) {
        print("{}", node.is_leaf ? "[" : "{");

        for (size_t i = 0; i < node.keys.size(); ++i) {
            if (i != 0) {
                print(", ");
            }

            print("{}", node.keys[i]);

            if (node.is_leaf && node.frequencies[i] > 1) {
                print(" x{}", node.frequencies[i]);
            }
        }

        print("{}", node.is_leaf ? "]" : "}");
    }

public:
    /// Строит B+ дерево порядка BIN_PLUS_TREE_M из исходных значений.
    /// В листьях одинаковые ключи объединяются в запись с частотой.
    void build(vector<int> const &values) {
        root.reset();

        if (values.empty()) {
            return;
        }

        vector<int> sorted_values = values;
        std::sort(sorted_values.begin(), sorted_values.end());

        // Объединяем одинаковые значения, сохраняя количество повторений.
        vector<int> unique_keys;
        vector<size_t> frequencies;

        for (int value : sorted_values) {
            if (unique_keys.empty() || unique_keys.back() != value) {
                unique_keys.push_back(value);
                frequencies.push_back(1);
            } else {
                ++frequencies.back();
            }
        }

        // Сначала равномерно формируем листья.
        vector<unique_ptr<Node>> level;
        size_t offset = 0;

        for (size_t group_size : make_group_sizes(
                 unique_keys.size(),
                 MAX_KEYS
             )) {
            auto leaf = std::make_unique<Node>(true);

            for (size_t i = 0; i < group_size; ++i) {
                leaf->keys.push_back(unique_keys[offset + i]);
                leaf->frequencies.push_back(frequencies[offset + i]);
            }

            // Связываем листья в отсортированном порядке.
            if (!level.empty()) {
                level.back()->next = leaf.get();
            }

            level.push_back(std::move(leaf));
            offset += group_size;
        }

        // Строим внутренние уровни снизу вверх.
        while (level.size() > 1) {
            vector<unique_ptr<Node>> parents;
            offset = 0;

            for (size_t group_size : make_group_sizes(
                     level.size(),
                     MAX_CHILDREN
                 )) {
                auto parent = std::make_unique<Node>(false);

                for (size_t i = 0; i < group_size; ++i) {
                    auto &child = level[offset + i];

                    // Ключ-разделитель равен минимуму правого поддерева.
                    if (i != 0) {
                        parent->keys.push_back(min_key(child.get()));
                    }

                    parent->children.push_back(std::move(child));
                }

                parents.push_back(std::move(parent));
                offset += group_size;
            }

            level = std::move(parents);
        }

        root = std::move(level.front());
    }

    void print_tree() const {
        if (root == nullptr) {
            println("    B+ дерево пусто.");
            return;
        }

        // Печать дерева по уровням.
        std::queue<Node const *> nodes;
        nodes.push(root.get());

        size_t level = 1;

        while (!nodes.empty()) {
            size_t level_size = nodes.size();

            print("    Уровень {}: ", level);

            for (size_t i = 0; i < level_size; ++i) {
                Node const *node = nodes.front();
                nodes.pop();

                print_node(*node);
                print("  ");

                for (auto const &child : node->children) {
                    nodes.push(child.get());
                }
            }

            println();
            ++level;
        }

        // Дополнительно показываем цепочку связанных листьев.
        Node const *leaf = root.get();

        while (!leaf->is_leaf) {
            leaf = leaf->children.front().get();
        }

        print("    Цепочка листьев: ");

        while (leaf != nullptr) {
            print_node(*leaf);

            if (leaf->next != nullptr) {
                print(" -> ");
            }

            leaf = leaf->next;
        }

        println();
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
    println("12. Листья в порядке возрастания: {}", bin_tree.get_leaf_values());
    task_13(bin_tree);
    task_14(bin_tree);
    println(
        "15. Последний уровень с положительными элементами: {}",
        bin_tree.last_level_with_positive()
    );

    auto maximums = bin_tree.level_maximums();
    println("16. Максимальные элементы:");
    for (size_t i = 0; i < maximums.size(); ++i) {
        println("    Уровень {}: {}", i + 1, maximums[i]);
    }

    auto level_counts = bin_tree.level_node_counts();
    println("17. Количество внутренних вершин и листьев:");
    for (size_t i = 0; i < level_counts.size(); ++i) {
        println(
            "    Уровень {}: внутренних вершин — {}, листьев — {}",
            i + 1,
            level_counts[i].first,
            level_counts[i].second
        );
    }

    println(
        "18. Cуммы элементов всех нечетных уровней: {}",
        bin_tree.sum_at_odd_levels()
    );
    task_19(bin_tree);

    auto strict_tree = bin_tree.clone();

    size_t removed = strict_tree->make_strict_binary();

    println("\n20. Удаление вершин для получения строго бинарного дерева:");
    println("    Количество удаленных вершин: {}", removed);
    println("    Количество оставшихся вершин: {}", strict_tree->count_nodes());
    println(
        "    Дерево является строго бинарным: {}",
        strict_tree->is_strict_binary()
    );
    println("\n    Полученное дерево:");
    strict_tree->print_tree();
    println();

    println("21. a) Инфиксный обход: {}", bin_tree.inorder());
    println("21. б) Постфиксный обход: {}", bin_tree.postorder());
    println("21. в) Префиксный обход: {}", bin_tree.preorder());

    auto values = bin_tree.inorder();

    println("\n22. Построение B+ дерева порядка {}:", BIN_PLUS_TREE_M);
    BPlusTree b_plus_tree;
    b_plus_tree.build(values);
    b_plus_tree.print_tree();

    println("\n23. Демонстрация красно-чёрного дерева:");
    RedBlackTree<int> red_black_tree;

    for (int value : values) {
        red_black_tree.insert(value);
    }

    println("    Количество вставленных элементов: {}", red_black_tree.size());
    red_black_tree.print_tree();
}
