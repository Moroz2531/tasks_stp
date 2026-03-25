#pragma once

#include <cstddef>
#include <iterator>
#include <utility>

#include "sharedptr.hpp"

template <typename T>
struct Node {
  T value;
  SharedPtr<Node> prev;
  SharedPtr<Node> next;

  Node(SharedPtr<Node> prev = nullptr, SharedPtr<Node> next = nullptr)
      : value{}, prev{prev}, next{next} {}
  Node(const T& val,
       SharedPtr<Node> prev = nullptr,
       SharedPtr<Node> next = nullptr)
      : value{val}, prev{prev}, next{next} {}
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

  reference operator*() { return n_->value; }
  pointer operator->() { return &(n_->value); }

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
  size_t size_;
  SharedPtr<Node<T>> front_, end_;

 public:
  using value_type = T;
  using iterator = ListIterator<T>;
  using const_iterator = ListIterator<const T>;
  using reverse_iterator = std::reverse_iterator<iterator>;
  using const_reverse_iterator = std::reverse_iterator<const_iterator>;

  LinkedList() : size_{}, front_{new Node<T>()}, end_{front_} {
    end_->prev = front_;
  }

  LinkedList(const LinkedList& other)
      : LinkedList(other.cbegin(), other.cend()) {}

  LinkedList(LinkedList&& other) noexcept
      : size_{std::exchange(other.size_, 0)},
        front_{std::exchange(other.front_, nullptr)},
        end_{std::exchange(other.end_, nullptr)} {}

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
  const T& back() const noexcept { return *(--cend()); }

  void push_front(const T& val) {
    SharedPtr n{new Node<T>(val, nullptr, front_)};
    ++size_;
    front_->prev = n;
    front_ = n;
  }

  void push_back(const T& val) {
    SharedPtr n{new Node<T>(val, empty() ? nullptr : end_->prev, end_)};
    if (empty())
      front_ = n;
    else
      end_->prev->next = n;
    end_->prev = n;
    ++size_;
  }

  bool empty() const noexcept { return size_ == 0; }
  size_t size() const noexcept { return size_; }

  void clear() noexcept {
    size_ = 0;
    while (front_ != end_) {
      SharedPtr tmp = front_->next;
      front_.reset();
      front_ = tmp;
    }
    end_->prev = front_;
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
