#include <cstddef>
#include <iostream>
#include <memory>
#include <print>
#include <random>
#include <vector>

using std::println;
using std::vector;
// using std::print;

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

  public:
    BinaryTreeNode<T>(T value) : value(value) {}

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
                return left_child->insert(new_value);
            } else {
                left_child.reset(new BinaryTreeNode<T>(new_value, this));
            }
        } else {
            if (right_child != nullptr) {
                return right_child->insert(new_value);
            } else {
                right_child.reset(new BinaryTreeNode<T>(new_value, this));
            }
        }
    }

    vector<T> get_sorted_values() const {
        vector<T> buf;

        BinaryTreeNode<T> const *current = this;
        BinaryTreeNode<T> const *prev = nullptr;

        while (current != nullptr) {
            BinaryTreeNode<T> const *next;

            if (prev == current->get_parent()) {
                if (current->get_left_child() != nullptr) {
                    next = current->get_left_child();
                } else {
                    buf.push_back(current->get_value());

                    if (current->get_right_child() != nullptr) {
                        next = current->get_right_child();
                    } else {
                        next = current->get_parent();
                    }
                }
            } else if (prev == current->get_left_child()) {
                buf.push_back(current->get_value());

                if (current->get_right_child() != nullptr) {
                    next = current->get_right_child();
                } else {
                    next = current->get_parent();
                }
            } else {
                next = current->get_parent();
            }
            prev = current;
            current = next;
        }

        return buf;
    }
};

template <typename T> class BinaryTree {
  private:
    std::unique_ptr<BinaryTreeNode<T>> root;

  public:
};

int main() {
    std::random_device rd;
    std::uniform_int_distribution<int> dist(FLOOR, CEILING);

    BinaryTreeNode<int> root(dist(rd));
    for (size_t i = 0; i < NODE_AMOUNT - 1; i++) {
        root.insert(dist(rd));
    }

    println("{}", root.get_sorted_values());
}
