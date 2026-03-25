#pragma once

#include <cstddef>
#include <iterator>
#include <memory>
// #include <utility>

// #include "sharedptr.hpp"

template <typename T>
using SharedPtr = std::shared_ptr<T>;

template <typename T>
using WeakPtr = std::weak_ptr<T>;

template <typename T>
struct Node {
  SharedPtr<T> value;
  SharedPtr<Node> prev;
  WeakPtr<Node> next;

  Node() : value{new T()} {}
  Node(const T& val,
       const SharedPtr<Node>& prev = nullptr,
       const SharedPtr<Node>& next = nullptr)
      : value{new T(val)}, prev{prev}, next{next} {}
};

template <typename T>
class ListIterator {
  SharedPtr<Node<T>> n_;

 public:
  using iterator_category = std::bidirectional_iterator_tag;
  using value_type = T;
  using difference_type = ptrdiff_t;
  using pointer = T*;
  using reference = T&;

  ListIterator() = default;
  ListIterator(const SharedPtr<Node<T>>& n) : n_{n} {}

  reference operator*() { return *n_->value; }
  pointer operator->() { return n_->value; }

  ListIterator& operator++() {
    n_ = n_->next.lock();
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
class ListIterator<const T> {
  SharedPtr<Node<T>> n_;

 public:
  using iterator_category = std::bidirectional_iterator_tag;
  using value_type = const T;
  using difference_type = ptrdiff_t;
  using pointer = const T*;
  using reference = const T&;

  ListIterator() = default;
  ListIterator(const SharedPtr<Node<T>>& n) : n_{n} {}

  reference operator*() const { return *n_->value; }
  pointer operator->() const { return n_->value; }

  ListIterator& operator++() {
    n_ = n_->next.lock();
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
  size_t size_;
  SharedPtr<Node<T>> end_, front_;

 public:
  using value_type = T;
  using iterator = ListIterator<T>;
  using const_iterator = ListIterator<const T>;
  using reverse_iterator = std::reverse_iterator<iterator>;
  using const_reverse_iterator = std::reverse_iterator<const_iterator>;

  LinkedList() : size_{}, end_{new Node<T>()}, front_{end_} {}

  LinkedList(const LinkedList& other)
      : LinkedList(other.cbegin(), other.cend()) {}

  LinkedList(LinkedList&& other) noexcept
      : size_{other.size_},
        end_{std::move(other.end_)},
        front_{std::move(other.front_)} {}

  ~LinkedList() = default;

  LinkedList(std::initializer_list<T> il) : LinkedList() {
    for (const auto& i : il)
      push_back(i);
  }

  template <typename It>
  LinkedList(It first, It last) : LinkedList() {
    for (; first != last; first++)
      push_back(*first);
  }

  LinkedList& operator=(const LinkedList& rhs) {
    if (this != &rhs) {
      LinkedList tmp{rhs};
      swap(tmp);
    }
    return *this;
  }

  LinkedList& operator=(LinkedList&& rhs) noexcept {
    if (this != &rhs)
      swap(rhs);
    return *this;
  }

  iterator begin() noexcept { return iterator{front_}; }
  iterator end() noexcept { return iterator{end_}; }

  const_iterator begin() const noexcept { return const_iterator{front_}; }
  const_iterator end() const noexcept { return const_iterator{end_}; }

  const_iterator cbegin() const noexcept { return const_iterator{front_}; }
  const_iterator cend() const noexcept { return const_iterator{end_}; }

  reverse_iterator rbegin() noexcept { return reverse_iterator{end()}; }
  reverse_iterator rend() noexcept { return reverse_iterator{begin()}; }

  const_reverse_iterator crbegin() const noexcept {
    return const_reverse_iterator{cend()};
  }
  const_reverse_iterator crend() const noexcept {
    return const_reverse_iterator{cbegin()};
  }

  const T& front() const noexcept { return *cbegin(); }
  const T& back() const noexcept { return *cend(); }

  void push_front(const T& val) {
    SharedPtr<Node<T>> n{new Node<T>(val, nullptr, front_)};
    if (empty())
      end_->value = n->value;
    ++size_;
    front_->prev = n;
    front_ = n;
  }

  void push_back(const T& val) {
    SharedPtr<Node<T>> n{new Node<T>(val, end_->prev, end_)};
    if (empty())
      front_ = n;
    else
      end_->prev->next = n;
    ++size_;
    end_->value = n->value;
    end_->prev = n;
  }

  bool empty() const noexcept { return size_ == 0; }
  size_t size() const noexcept { return size_; }

  void clear() noexcept {
    size_ = 0;
    end_.reset(new Node<T>());
    front_ = end_;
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
