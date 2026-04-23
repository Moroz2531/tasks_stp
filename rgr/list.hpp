#pragma once

#include <utility>

#include "sharedptr.hpp"
#include "uniqueptr.hpp"

namespace containers {

template <typename T>
struct ListNode {
  T val{};
  SharedPtr<ListNode> next{nullptr};

  ListNode() = default;
  ListNode(const T& val) : val{val} {}
};

template <typename T>
class ListIterator {
  ListNode<T>* n_;

 public:
  using iterator_category = std::forward_iterator_tag;
  using value_type = T;
  using difference_type = ptrdiff_t;
  using pointer = T*;
  using reference = T&;

  ListIterator(ListNode<T>* n = nullptr) : n_{n} {}

  reference operator*() { return n_->val; }
  pointer operator->() { return &n_->val; }

  ListIterator& operator++() {
    n_ = n_->next.operator->();
    return *this;
  }

  ListIterator operator++(int) {
    ListIterator temp{*this};
    ++(*this);
    return temp;
  }

  auto operator<=>(const ListIterator& it) const = default;

  ListNode<T>* node() noexcept { return n_; }
};

/* однонаправленный список */
template <typename T>
class List {
 public:
  using iterator = ListIterator<T>;

  List() = default;
  List(const List& other) : size_{other.size_} {
    if (size_) {
      front_ = make_shared<ListNode<T>>(other.front_->val);

      for (auto other_front = other.front_->next, front = front_;
           other_front != nullptr;
           front = front->next, other_front = other_front->next) {
        auto node = make_shared<ListNode<T>>(other_front->val);
        front->next = node;
      }
    }
  }

  List(List&& other) noexcept : front_{other.front_}, size_{other.size_} {}

  List& operator=(const List& rhs) {
    if (this != &rhs) {
      List temp{rhs};
      swap(temp);
    }
    return *this;
  }

  List& operator=(List&& rhs) noexcept {
    if (this != &rhs)
      swap(rhs);
    return *this;
  }

 public:
  iterator begin() {
    return iterator(front_ != nullptr ? front_->next.operator->() : nullptr);
  }
  iterator end() { return iterator(nullptr); }

  iterator push_front(const T& val) {
    auto node = make_shared<ListNode<T>>();

    if (front_ == nullptr) {
      new (&node->val) T(val);
      front_ = make_shared<ListNode<T>>();
      front_->next = node;
    } else {
      new (&front_->val) T(val);
      node->next = front_;
      front_ = node;
    }
    ++size_;
    return iterator(front_.operator->());
  }

  void clear() noexcept {
    while (front_ != nullptr)
      front_ = front_->next;
    size_ = 0;
  }

  void erase_after(iterator pos) noexcept {
    if (pos == end())
      return;
    ListNode<T>* cur = pos.node();
    ListNode<T>* next = cur->next.operator->();
    cur->next = next->next;
    --size_;
  }

  bool empty() const noexcept { return !size_; }

  size_t size() const noexcept { return size_; }

 private:
  void swap(List& rhs) noexcept {
    std::swap(front_, rhs.front_);
    std::swap(size_, rhs.size_);
  }

 private:
  SharedPtr<ListNode<T>> front_{nullptr};
  size_t size_{0};
};

};  // namespace containers
