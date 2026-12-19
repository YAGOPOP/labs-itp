#pragma once

#include <cstddef>
#include <print>
#include <string>

/// Красно-чёрное бинарное дерево поиска.
/// Повторяющиеся ключи допускаются.
template <typename T>
class RedBlackTree {
  private:
    enum class Color {
        Red,
        Black
    };

    struct Node {
        T value;
        std::size_t occurrences = 1;
        Color color = Color::Red;
        Node *parent = nullptr;
        Node *left = nullptr;
        Node *right = nullptr;

        explicit Node(T const &initial_value, Node *parent_node)
            : value(initial_value), parent(parent_node) {}
    };

    Node *root = nullptr;
    std::size_t value_count = 0;

    static Color color_of(Node const *node) {
        return node == nullptr ? Color::Black : node->color;
    }

    void rotate_left(Node *node) {
        Node *pivot = node->right;

        node->right = pivot->left;
        if (pivot->left != nullptr) {
            pivot->left->parent = node;
        }

        pivot->parent = node->parent;

        if (node->parent == nullptr) {
            root = pivot;
        } else if (node == node->parent->left) {
            node->parent->left = pivot;
        } else {
            node->parent->right = pivot;
        }

        pivot->left = node;
        node->parent = pivot;
    }

    void rotate_right(Node *node) {
        Node *pivot = node->left;

        node->left = pivot->right;
        if (pivot->right != nullptr) {
            pivot->right->parent = node;
        }

        pivot->parent = node->parent;

        if (node->parent == nullptr) {
            root = pivot;
        } else if (node == node->parent->right) {
            node->parent->right = pivot;
        } else {
            node->parent->left = pivot;
        }

        pivot->right = node;
        node->parent = pivot;
    }

    void fix_insert(Node *node) {
        while (node != root && color_of(node->parent) == Color::Red) {
            Node *parent = node->parent;
            Node *grandparent = parent->parent;

            if (parent == grandparent->left) {
                Node *uncle = grandparent->right;

                if (color_of(uncle) == Color::Red) {
                    parent->color = Color::Black;
                    uncle->color = Color::Black;
                    grandparent->color = Color::Red;
                    node = grandparent;
                } else {
                    if (node == parent->right) {
                        node = parent;
                        rotate_left(node);
                        parent = node->parent;
                        grandparent = parent->parent;
                    }

                    parent->color = Color::Black;
                    grandparent->color = Color::Red;
                    rotate_right(grandparent);
                }
            } else {
                Node *uncle = grandparent->left;

                if (color_of(uncle) == Color::Red) {
                    parent->color = Color::Black;
                    uncle->color = Color::Black;
                    grandparent->color = Color::Red;
                    node = grandparent;
                } else {
                    if (node == parent->left) {
                        node = parent;
                        rotate_right(node);
                        parent = node->parent;
                        grandparent = parent->parent;
                    }

                    parent->color = Color::Black;
                    grandparent->color = Color::Red;
                    rotate_left(grandparent);
                }
            }
        }

        root->color = Color::Black;
    }

    static void print_subtree(Node const *node, std::size_t depth) {
        if (node == nullptr) {
            return;
        }

        // Выводим правое поддерево сверху, чтобы дерево было повернуто.
        print_subtree(node->right, depth + 1);

        std::println(
            "{}{}({}{})",
            std::string(depth * 4U, ' '),
            node->color == Color::Red ? "R" : "B",
            node->value,
            node->occurrences > 1
                ? std::string(" x") + std::to_string(node->occurrences)
                : std::string{}
        );

        print_subtree(node->left, depth + 1);
    }

    static void destroy_subtree(Node *node) {
        if (node == nullptr) {
            return;
        }

        destroy_subtree(node->left);
        destroy_subtree(node->right);
        delete node;
    }

  public:
    RedBlackTree() = default;

    ~RedBlackTree() {
        destroy_subtree(root);
    }

    RedBlackTree(RedBlackTree const &) = delete;
    RedBlackTree &operator=(RedBlackTree const &) = delete;
    RedBlackTree(RedBlackTree &&) = delete;
    RedBlackTree &operator=(RedBlackTree &&) = delete;

    /// Вставляет ключ и восстанавливает свойства красно-чёрного дерева.
    void insert(T const &value) {
        Node *parent = nullptr;
        Node *current = root;

        // Находим место вставки как в обычном бинарном дереве поиска.
        // Повторные ключи учитываем в счётчике существующего узла:
        // так повороты не нарушают правило упорядочивания ключей.
        while (current != nullptr) {
            parent = current;

            if (value == current->value) {
                ++current->occurrences;
                ++value_count;
                return;
            }

            current = value < current->value ? current->left : current->right;
        }

        auto *new_node = new Node(value, parent);

        if (parent == nullptr) {
            root = new_node;
        } else if (value < parent->value) {
            parent->left = new_node;
        } else {
            parent->right = new_node;
        }

        ++value_count;
        fix_insert(new_node);
    }

    /// Печатает дерево боком: корень чёрный, красные узлы помечены R,
    /// чёрные узлы — B.
    void print_tree() const {
        if (root == nullptr) {
            std::println("(дерево пусто)");
            return;
        }

        print_subtree(root, 0);
    }

    std::size_t size() const {
        return value_count;
    }

    bool empty() const {
        return root == nullptr;
    }
};
