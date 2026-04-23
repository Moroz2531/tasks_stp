#pragma once

#include <functional>
#include <stdexcept>

#include "list.hpp"

namespace containers {

template <typename Key, typename Value>
struct HashTableNodeData {
  std::pair<const Key, Value> pkv{};
  size_t hash{};
};

enum class State { Free, Busy, Delete };

template <typename Key, typename Value>
struct HashTableIndexNode {
  State st{State::Free};
  typename List<HashTableNodeData<Key, Value>>::iterator it;
};

template <typename Key, typename Value>
class HashTableIterator {
 public:
  using list_iterator = typename List<HashTableNodeData<Key, Value>>::iterator;

  HashTableIterator(list_iterator it) : it_{it} {}

 public:
  using iterator_category = std::forward_iterator_tag;
  using value_type = HashTableNodeData<Key, Value>;
  using difference_type = ptrdiff_t;
  using pointer = HashTableNodeData<Key, Value>*;
  using reference = HashTableNodeData<Key, Value>&;

  reference operator*() { return *it_; }
  pointer operator->() { return &*it_; }

  HashTableIterator& operator++() {
    ++it_;
    return *this;
  }

  HashTableIterator operator++(int) {
    HashTableIterator temp{*this};
    ++it_;
    return temp;
  }

  auto operator<=>(const HashTableIterator& it) const = default;

 private:
  ListIterator<HashTableNodeData<Key, Value>> it_;
};

template <typename Key, typename Value, typename Hash>
class HashTable : private Hash {
 public:
  explicit HashTable(size_t capacity = 13)
      : capacity_{capacity},
        t_{make_unique<HashTableIndexNode<Key, Value>[]>(capacity_)} {}

  HashTable(const HashTable& other)
      : size_{other.size_},
        capacity_{other.capacity_},
        t_{make_unique<HashTableIndexNode<Key, Value>[]>(capacity_)} {
    for (auto it : other.n_)
      insert(it.pkv.first, it.pkv.second);
  }

  HashTable(HashTable&& other) noexcept = default;
  ~HashTable() = default;

  HashTable& operator=(const HashTable& rhs) {
    if (this != &rhs) {
      HashTable temp{rhs};
      swap(temp);
    }
    return *this;
  }

  HashTable& operator=(HashTable&& rhs) = default;

 public:
  using iterator = HashTableIterator<Key, Value>;

  Value& operator[](Key&& k) {
    auto it = find(k);
    if (it != end())
      return it->pkv.second;
    insert(k, 0, false);
    return find(k)->pkv.second;
  }

  Value& at(const Key& k) {
    iterator it = find(k);
    if (it == end())
      throw std::out_of_range("Incorrect key");
    return it.pkv.second;
  }

  iterator begin() { return iterator(n_.begin()); }
  iterator end() { return iterator(n_.end()); }

  void insert(const Key& k, const Value& val, bool assign = false) {
    if (capacity_ == size_)
      realloc();

    size_t h = hash(k);
    size_t curIndex = h % capacity_, wrIndex;
    bool flagFindDel = false;

    for (size_t cntJump = 0;
         cntJump < capacity_ && t_[curIndex].st != State::Free;
         ++cntJump, curIndex = (curIndex + 1) % capacity_) {
      if (t_[curIndex].st == State::Delete) {
        if (!flagFindDel) {
          wrIndex = curIndex;
          flagFindDel = true;
        }
        continue;
      }
      auto it = t_[curIndex].it;
      ++it;
      if (it->pkv.first == k) {
        if (assign)
          it->pkv.second = val;
        return;
      }
    }
    if (!flagFindDel)
      wrIndex = curIndex;
    t_[wrIndex].it = n_.push_front(
        HashTableNodeData<Key, Value>(std::pair<Key, Value>{k, val}, h));
    t_[wrIndex].st = State::Busy;
    ++size_;
  }

  size_t size() const noexcept { return size_; }
  size_t capacity() const noexcept { return capacity_; }

  iterator erase(iterator first, iterator last) noexcept {
    auto find_node_in_table = [&](size_t index, iterator cmp) {
      for (auto it = t_[index].it; ++it != cmp; it = t_[index].it)
        index = (index + 1) % capacity_;
      return index;
    };

    for (; first != last; ++first) {
      size_t curIndex = find_node_in_table(first.hash % capacity_, first);

      auto nFirst = first;
      ++nFirst;
      size_t curNextIndex = find_node_in_table(nFirst.hash % capacity_, nFirst);

      n_.erase_after(t_[curIndex].it);
      t_[curNextIndex].it = t_[curIndex].it;
      t_[curIndex].st = State::Delete;
      --size_;
    }
    return last;
  }

  iterator find(const Key& k) noexcept {
    size_t curIndex = hash(k) % capacity_;

    for (size_t cntJump = 0;
         cntJump < capacity_ && t_[curIndex].st != State::Free;
         ++cntJump, curIndex = (curIndex + 1) % capacity_) {
      auto it = t_[curIndex].it;
      ++it;
      if (t_[curIndex].st != State::Delete && it->pkv.first == k)
        return iterator(t_[curIndex].it);
    }
    return end();
  }

  bool contains(const Key& k) const noexcept { return find(k) != end(); }

 private:
  size_t hash(const Key& k) const { return Hash::operator()(k); }

  void realloc() {
    auto find_free_node = [](const HashTable& ht, size_t index) {
      while (ht.t_[index].st != State::Busy)
        index = (index + 1) % ht.capacity_;
      return index;
    };

    auto find_node = [&](size_t index, const Key& k) {
      while (t_[index].it->pkv.first != k)
        index = (index + 1) % capacity_;
      return index;
    };

    size_t curCapacity = capacity_ * 2;
    HashTable temp{curCapacity};
    temp.size_ = size_;

    for (auto it : n_) {
      size_t freeNodeIndex = find_free_node(temp, it.hash % curCapacity);
      size_t nodeIndex = find_node(it.hash % capacity_, it.pkv.first);
      temp.t_[freeNodeIndex] = t_[nodeIndex];
    }
    temp.n_ = std::move(n_);
    swap(temp);
  }

  void swap(HashTable& rhs) noexcept {
    std::swap(size_, rhs.size_);
    std::swap(capacity_, rhs.capacity_);
    std::swap(t_, rhs.t_);
    std::swap(n_, rhs.n_);
  }

 private:
  size_t size_{}, capacity_{};
  UniquePtr<HashTableIndexNode<Key, Value>[]> t_;
  List<HashTableNodeData<Key, Value>> n_;
};

template <typename Key, typename Value, typename Hash>
class HashMapIterator {
 public:
  using ht_iterator = typename HashTable<Key, Value, Hash>::iterator;

  HashMapIterator(ht_iterator it) : it_{it} {}

 public:
  using iterator_category = std::forward_iterator_tag;
  using value_type = std::pair<const Key, Value>;
  using difference_type = ptrdiff_t;
  using pointer = std::pair<const Key, Value>*;
  using reference = std::pair<const Key, Value>&;

  reference operator*() { return it_->pkv; }
  pointer operator->() { return &it_->pkv; }

  HashMapIterator& operator++() {
    ++it_;
    return *this;
  }
  HashMapIterator operator++(int) {
    HashMapIterator temp{*this};
    ++it_;
    return temp;
  }

  auto operator<=>(const HashMapIterator& it) const = default;

 private:
  HashTableIterator<Key, Value> it_;
};

template <typename Key, typename Value, typename Hash = std::hash<Key>>
class HashMap {
 public:
  HashMap() = default;
  HashMap(const HashMap& other) = default;
  HashMap(HashMap&& other) noexcept = default;
  ~HashMap() = default;

  HashMap& operator=(const HashMap& rhs) = default;
  HashMap& operator=(HashMap&& rhs) noexcept = default;

 public:
  using iterator = HashMapIterator<Key, Value, Hash>;

  Value& operator[](Key&& key) { return ht_[std::forward<Key>(key)]; }
  const Value& operator[](Key&& key) const {
    return ht_[std::forward<Key>(key)];
  }

  iterator begin() { return iterator(ht_.begin()); }
  iterator end() { return iterator(ht_.end()); }

  Value& at(const Key& key) { return ht_.at(key); }
  const Value& at(const Key& key) const { return ht_.at(key); }

  bool empty() const noexcept { return !ht_.size(); }

  void insert(const Key& key, const Value& val) { ht_.insert(key, val); }
  void insert_or_assign(const Key& key, const Value& val) {
    ht_.insert(key, val, true);
  }

  iterator erase(iterator first, iterator last) noexcept {
    return iterator(ht_.erase(first, last));
  }

  iterator find(const Key& key) noexcept { return iterator(ht_.find(key)); }

  bool contains(const Key& key) const noexcept { return ht_.contains(key); }

 private:
  HashTable<Key, Value, Hash> ht_;
};

}  // namespace containers
