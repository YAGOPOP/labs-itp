#include <cstddef>
#include <iostream>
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

template <typename T> class BTreeNode {
  private:
    T value;
    BTreeNode<T> *parent = nullptr;
    BTreeNode<T> *left_child = nullptr;
    BTreeNode<T> *right_child = nullptr;

    BTreeNode<T>(T value, BTreeNode<T> *parent)
        : value(value), parent(parent) {}

  public:
    BTreeNode<T>(T value) : value(value) {}

    T const &get_value() const { return value; }

    BTreeNode<T> *get_parent() const { return parent; }
    BTreeNode<T> *get_left_child() const { return left_child; }
    BTreeNode<T> *get_right_child() const { return right_child; }

    bool is_leaf() const {
        return left_child == nullptr && right_child == nullptr;
    }

    void insert(T new_value) {
        if (new_value <= value) {
            if (left_child != nullptr) {
                return left_child->insert(new_value);
            } else {
                left_child = new BTreeNode<T>(new_value, this);
            }
        } else {
            if (right_child != nullptr) {
                return right_child->insert(new_value);
            } else {
                right_child = new BTreeNode<T>(new_value, this);
            }
        }
    }

    vector<T> get_sorted_values() {
        vector<T> buf;

        BTreeNode<T> *current = this;
        BTreeNode<T> *prev = nullptr;

        while (current != nullptr) {
            BTreeNode<T> *next;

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

template <typename T> class BTree {
  private:
    BTreeNode<T> *root;

  public:
};

int main() {
    std::random_device rd;
    std::uniform_int_distribution<int> dist(FLOOR, CEILING);

    BTreeNode<int> root(dist(rd));
    for (size_t i = 0; i < NODE_AMOUNT - 1; i++) {
        root.insert(dist(rd));
    }

    println("{}", root.get_sorted_values());
}
