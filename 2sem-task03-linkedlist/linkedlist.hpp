
#include <stddef.h>
#include <utility>

template <typename T>
struct Node {
  Node* next_{nullptr};
  Node* prev_{nullptr};
  T value_{};

  Node(const T& other) : next_{nullptr}, prev_{nullptr}, value_{other.value_} {}
};

template <typename T>
class It {
  Node<T>* n_;

 public:
  explicit It(Node<T>* n = nullptr) : n_{n} {}

  T& operator*() const { return n_->value; }

  It& operator++() {
    n_ = n_->next;
    return *this;
  }

  It& operator--() {
    n_ = n_->prev;
    return *this;
  }

  bool operator!=(const It& it) const { return n_ != it.n_; }
  bool operator==(const It& it) const { return n_ == it.n_; }

  operator T(){return n_->value_};
};

template <typename T>
class ConstIt {};

template <typename T>
class LinkedList {
  Node<T>*front_{nullptr}, *back_{nullptr};
  size_t size_{0};

 public:
  LinkedList() = default;
  LinkedList(It begin, It end) {
    Node<T>* tmp = front_;
    for (; begin != end; begin++) {
      if (tmp == nullptr) {
        tmp = new<Node<T>*>(begin);
      } else {
        while (tmp->next_ != nullptr)
          tmp = tmp->next_;
        tmp->next_ = new<Node<T>*>(begin);
      }
      back_->prev_ = tmp;
    }
  }

  LinkedList(const LinkedList& other) {}

  LinkedList(LinkedList&& other) noexcept {}

  ~LinkedList() { clear(); }

  LinkedList& operator=(const LinkedList& rhs);

  LinkedList& operator=(LinkedList&& rhs) noexcept;

  It<T> begin() { return It(front_); }
  It<T> end() { return It(); }
  It<T> rbegin() { return It(back_); }
  It<T> rend() { return It(); }

  bool empty() const noexcept { return size_ ? false : true; }
  size_t size() const noexcept { return size_; }
  void clear() {}
};
