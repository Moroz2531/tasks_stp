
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
class ListIterator {
  Node<T>* n_;

 public:
  using iterator_category = std::bidirectional_iterator_tag;
  using value_type = T;
  using difference_type = ptrdiff_t;
  using pointer = value_type*;
  using reference = value_type&;

  ListIterator() = default;
  ListIterator(Node<T>* n) : n_{n} {}

  reference operator*() const { return n_->value; }
  pointer operator->() const { return &(n_->value); }

  ListIterator& operator++() {
    n_ = n_->next;
    return *this;
  }

  ListIterator& operator--() {
    n_ = n_->prev;
    return *this;
  }

  ListIterator operator++(int) {
    ListIterator tmp{*this};
    ++(*this);
    return tmp;
  }

  ListIterator operator--(int) {
    ListIterator tmp{*this};
    --(*this);
    return tmp;
  }

  bool operator!=(const ListIterator& it) const { return n_ != it.n_; }
  bool operator==(const ListIterator& it) const { return n_ == it.n_; }

  operator ListIterator<const T>() { return ListIterator<const T>{n_}; }
};

template <typename T>
class ListIterator<const T> {
  Node<T>* n_{nullptr};

 public:
  using iterator_category = std::bidirectional_iterator_tag;
  using value_type = const T;
  using difference_type = ptrdiff_t;
  using pointer = value_type*;
  using reference = value_type&;

  ListIterator() = default;
  ListIterator(Node<T>* n) : n_{n} {}

  reference operator*() const { return n_->value; }
  pointer operator->() const { return &(n_->value); }

  ListIterator& operator++() {
    n_ = n_->next;
    return *this;
  }

  ListIterator& operator--() {
    n_ = n_->prev;
    return *this;
  }

  ListIterator operator++(int) {
    ListIterator tmp{*this};
    ++(*this);
    return tmp;
  }

  ListIterator operator--(int) {
    ListIterator tmp{*this};
    --(*this);
    return tmp;
  }

  bool operator!=(const ListIterator& it) const { return n_ != it.n_; }
  bool operator==(const ListIterator& it) const { return n_ == it.n_; }
};

template <typename T>
class LinkedList {
  size_t size_{};
  Node<T>*front_{nullptr}, *end_{nullptr};
  constexpr static T latch_{};

 public:
  using value_type = T;
  using iterator = ListIterator<value_type>;
  using const_iterator = ListIterator<const value_type>;
  using reverse_iterator = std::reverse_iterator<iterator>;
  using const_reverse_iterator = std::reverse_iterator<const_iterator>;

  LinkedList() = default;

  LinkedList(const LinkedList& other)
      : LinkedList(other.cbegin(), other.cend()) {}

  LinkedList(LinkedList<T>&& other) noexcept
      : size_{std::exchange(other.size_, 0)},
        front_{std::exchange(other.front_, nullptr)},
        end_{std::exchange(other.end_, nullptr)} {}

  ~LinkedList() { clear(); }

  LinkedList(std::initializer_list<T> il) {
    for (const auto& i : il)
      push_back(i);
  }

  template <typename It>
  LinkedList(It first, It last) {
    for (; first != last; first++)
      push_back(*first);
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
  iterator end() noexcept { return iterator{end_}; }

  const_iterator begin() const noexcept { return const_iterator{front_}; }
  const_iterator end() const noexcept { return const_iterator{end_}; }

  const_iterator cbegin() const noexcept { return const_iterator{front_}; }
  const_iterator cend() const noexcept { return const_iterator{end_}; }

  reverse_iterator rbegin() noexcept {
    return reverse_iterator{iterator{end()}};
  }
  reverse_iterator rend() noexcept {
    return reverse_iterator{iterator{begin()}};
  }

  const_reverse_iterator crbegin() const noexcept {
    return const_reverse_iterator{const_iterator{end()}};
  }
  const_reverse_iterator crend() const noexcept {
    return const_reverse_iterator{const_iterator{begin()}};
  }

  const T& front() const noexcept { return front_ ? front_->value : latch_; }
  const T& back() const noexcept { return end_ ? end_->prev->value : latch_; }

  void push_front(const T& val) {
    Node<T>* n = new Node<T>(val);

    if (front_) {
      front_->prev = n;
      n->next = front_;
    } else {
      end_ = new Node<T>();
      end_->prev = n;
      n->next = end_;
    }
    front_ = n;
    size_++;
  }

  void push_back(const T& val) {
    Node<T>* n = new Node<T>(val);

    if (end_) {
      n->prev = end_->prev;
      end_->prev->next = n;
      n->next = end_;
    } else {
      end_ = new Node<T>();
      n->next = end_;
      front_ = n;
    }
    end_->prev = n;
    size_++;
  }

  bool empty() const noexcept { return size_ == 0; }
  size_t size() const noexcept { return size_; }
  void clear() noexcept {
    size_ = 0;
    while (front_ != nullptr) {
      Node<T>* tmp = front_;
      front_ = front_->next;
      delete tmp;
    }
    end_ = nullptr;
  }

 private:
  void swap(LinkedList<T>& rhs) noexcept {
    std::swap(size_, rhs.size_);
    std::swap(front_, rhs.front_);
    std::swap(end_, rhs.end_);
  }
};

template <typename It>
LinkedList(It first, It last)
    -> LinkedList<typename std::iterator_traits<It>::value_type>;
