
#include <cstddef>
#include <iterator>
#include <utility>

template <typename T>
struct Node {
  Node* next_{nullptr};
  Node* prev_{nullptr};
  T value_{};
};

template <typename T>
class It {
  Node<T>* n_;

 public:
  using iterator_category = std::bidirectional_iterator_tag;
  using value_type = T;
  using difference_type = ptrdiff_t;
  using pointer = T*;
  using reference = T&;

  explicit It(Node<T>* n = nullptr) : n_{n} {}

  reference operator*() const { return n_->value_; }
  pointer operator->() const { return &(n_->value_); }

  It& operator++() {
    n_ = n_->next_;
    return *this;
  }

  It& operator--() {
    n_ = n_->prev_;
    return *this;
  }

  It operator++(int) {
    It tmp{*this};
    ++(*this);
    return tmp;
  }

  It operator--(int) {
    It tmp{*this};
    --(*this);
    return tmp;
  }

  bool operator!=(const It& it) const { return n_ != it.n_; }
  bool operator==(const It& it) const { return n_ == it.n_; }
};

template <typename T>
class ConstIt {};

template <typename T>
class LinkedList {
  size_t size_{};
  Node<T>*front_{nullptr}, *back_{nullptr};

 public:
  LinkedList() = default;
  LinkedList(It<T> begin, It<T> end) : LinkedList() {
    LinkedList<T>* tmp{front_};
    for (; begin != end; begin++) {
      if (front_ == nullptr) {
        tmp = new Node<T>(begin);
        tmp->next_ = back_;
      } else {
        tmp = tmp->next;
        tmp = new Node<T>(begin);
      }
      back_ = tmp;
    }
  }

  LinkedList(const LinkedList& other)
      : LinkedList(other.begin(), other.end()) {}

  LinkedList(LinkedList<T>&& other) noexcept
      : size_{other.size_},
        front_{std::exchange(other.front_, nullptr)},
        back_{std::exchange(other.back_, nullptr)} {}

  ~LinkedList() { clear(); }

  LinkedList& operator=(const LinkedList& rhs) {
    if (this != &rhs)
      LinkedList(rhs).swap(*this);

    return *this;
  }

  LinkedList& operator=(LinkedList&& rhs) noexcept {
    if (this != &rhs)
      LinkedList(std::move(rhs)).swap(*this);

    return *this;
  }

  It<T> begin() { return It(front_); }
  It<T> end() { return It(back_); }
  It<T> rbegin() { return It(back_); }
  It<T> rend() { return It(front_); }

  bool empty() const noexcept { return size_ ? false : true; }
  size_t size() const noexcept { return size_; }
  void clear() noexcept {}

 private:
  void swap(LinkedList<T>& rhs) noexcept {
    std::swap(size_, rhs.size_);
    std::swap(front_, rhs.front_);
    std::swap(back_, rhs.back_);
  }
};
