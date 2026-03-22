
#include <cstddef>
#include <iterator>
#include <utility>

template <typename T>
struct Node {
  T value{};
  Node* next{nullptr};
  Node* prev{nullptr};

  Node() = default;
  Node(const T& val) : value{val} {}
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

  It() : n_{nullptr} {}
  It(Node<T>* n) : n_{n} {}

  reference operator*() const { return n_->value; }
  pointer operator->() const { return &(n_->value); }

  It& operator++() {
    n_ = n_->next;
    return *this;
  }

  It& operator--() {
    n_ = n_->prev;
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

  operator It<const T>() { return It<const T>{n_}; }
};

template <typename T>
class It<const T> {
  Node<T>* n_;

 public:
  using iterator_category = std::bidirectional_iterator_tag;
  using value_type = const T;
  using difference_type = ptrdiff_t;
  using pointer = const T*;
  using reference = const T&;

  It() : n_{nullptr} {}
  explicit It(Node<T>* n) : n_{n} {}

  reference operator*() const { return n_->value; }
  pointer operator->() const { return &(n_->value); }

  It& operator++() {
    n_ = n_->next;
    return *this;
  }

  It& operator--() {
    n_ = n_->prev;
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
It(Node<T>*) -> It<T>;

template <typename T>
class LinkedList {
  size_t size_{};
  Node<T>*front_{nullptr}, *back_{nullptr};

 public:
  using iterator = It<T>;
  using const_iterator = It<const T>;
  using reverse_iterator = std::reverse_iterator<iterator>;
  using const_reverse_iterator = std::reverse_iterator<const_iterator>;

  LinkedList() = default;

  LinkedList(const LinkedList& other)
      : LinkedList(other.begin(), other.end()) {}

  LinkedList(LinkedList<T>&& other) noexcept
      : size_{std::exchange(other.size_, 0)},
        front_{std::exchange(other.front_, nullptr)},
        back_{std::exchange(other.back_, nullptr)} {}

  ~LinkedList() { clear(); }

  LinkedList(std::initializer_list<T> il) {
    for (const auto& i : il)
      push_back(i);
  }

  LinkedList(const_iterator cbegin, const_iterator cend) {
    for (; cbegin != cend; cbegin++)
      push_back(*cbegin);
  }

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

  iterator begin() noexcept { return iterator{front_}; }
  iterator end() noexcept { return iterator{back_}; }

  const_iterator begin() const noexcept { return const_iterator{front_}; }
  const_iterator end() const noexcept { return const_iterator{back_}; }

  const_iterator cbegin() const noexcept { return const_iterator{front_}; }
  const_iterator cend() const noexcept { return const_iterator{back_}; }

  reverse_iterator rbegin() noexcept { return reverse_iterator{end()}; }
  reverse_iterator rend() noexcept { return reverse_iterator{begin()}; }

  const_reverse_iterator crbegin() const noexcept {
    return const_reverse_iterator{end()};
  }
  const_reverse_iterator crend() const noexcept {
    return const_reverse_iterator{begin()};
  }

  const T& front() const noexcept { return *begin(); }
  const T& back() const noexcept { return *end(); }

  void push_front(const T& val) {
    Node<T>* n = new Node<T>(val);

    if (front_ != nullptr) {
      front_->prev = n;
      n->next = front_;
    } else
      back_ = n;
    front_ = n;
    size_++;
  }

  void push_back(const T& val) {
    Node<T>* n = new Node<T>(val);

    if (back_ != nullptr) {
      back_->next = n;
      n->prev = back_;
    } else
      front_ = n;
    back_ = n;
    size_++;
  }

  bool empty() const noexcept { return size_ ? false : true; }
  size_t size() const noexcept { return size_; }
  void clear() noexcept {
    size_ = 0;
    while (front_ != nullptr) {
      Node<T>* tmp = front_;
      front_ = front_->next;
      delete tmp;
    }
    back_ = nullptr;
  }

 private:
  void swap(LinkedList<T>& rhs) noexcept {
    std::swap(size_, rhs.size_);
    std::swap(front_, rhs.front_);
    std::swap(back_, rhs.back_);
  }
};
