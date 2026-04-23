#pragma once

#ifdef 0

#include <functional>
#include <iterator>
#include <stdexcept>
#include <utility>

namespace containers {

template <typename Key, typename Value>
struct NodeTable {
  enum class State { Free, Busy, Delete, End };

  State st{Free};
  std::pair<const Key, Value>* pkv{nullptr};

  NodeTable() = default;
  NodeTable(const std::pair<Key, Value>& pair)
      : st{Busy}, pkv{new std::pair<Key, Value>(pair)} {}

  NodeTable(const NodeTable& other) : st{other.st} {
    pkv = (st == Busy) ? new std::pair<Key, Value>(*other.pkv) : nullptr;
  }

  NodeTable(NodeTable&& other) noexcept
      : st{other.st}, pkv{std::exchange(other.pkv, nullptr)} {}

  ~NodeTable() { reset(); }

  NodeTable& operator=(const NodeTable& rhs) {
    if (this != &rhs) {
      NodeTable temp{rhs};
      swap(temp);
    }
    return *this;
  }

  NodeTable& operator=(NodeTable&& rhs) noexcept {
    if (this != &rhs)
      swap(rhs);
    return *this;
  }

  void reset(const std::pair<Key, Value>* pair = nullptr) {
    if (pair) {
      NodeTable temp{*pair};
      swap(temp);
    } else if (st == Busy) {
      st = Delete;
      delete pkv;
    }
  }

 private:
  void swap(const NodeTable& rhs) noexcept {
    std::swap(st, rhs.st);
    std::swap(pkv, rhs.pkv);
  }
};

template <typename Key, typename Value>
struct DataHashTable {
  size_t capacity, size;
  NodeTable<Key, Value>* node;

  DataHashTable(size_t capacity)
      : capacity{capacity},
        size{0},
        node{new NodeTable<Key, Value>[capacity] + 1} {
    node[capacity].st = End;
  }

  DataHashTable(const DataHashTable& other)
      : capacity{other.capacity},
        size{other.size},
        node{static_cast<NodeTable<Key, Value>*>(
            ::operator new[](sizeof(NodeTable<Key, Value>) * capacity + 1))} {
    for (size_t i = 0; i < capacity + 1; i++)
      new (node + i) NodeTable<Key, Value>(other.node[i]);
  }

  DataHashTable(DataHashTable&& other) noexcept
      : capacity{std::exchange(other.capacity, 0)},
        size{other.size},
        node{std::exchange(other.node, nullptr)} {}

  ~DataHashTable() {
    for (size_t i = 0; i < capacity; i++)
      node[i].~NodeTable();
    ::operator delete[](node);
  }

  DataHashTable& operator=(const DataHashTable& rhs) {
    if (this != &rhs) {
      DataHashTable temp(rhs);
      swap(rhs);
    }
    return *this;
  }

  DataHashTable& operator=(DataHashTable&& rhs) noexcept {
    if (this != &rhs)
      swap(rhs);
    return *this;
  }

 private:
  swap(DataHashTable& rhs) noexcept {
    std::swap(capacity, rhs.capacity);
    std::swap(size, rhs.size);
    std::swap(node, rhs.node);
  }
};

template <typename Key, typename Value>
class HashMapIterator {
 public:
  using iterator_category = std::forward_iterator;
  using value_type = std::pair<const Key, Value>;
  using difference_type = ptrdiff_t;
  using pointer = std::pair<const Key, Value>*;
  using reference = std::pair<const Key, Value>&;

 public:
  HashMapIterator(NodeTable<Key, Value>* data) : data_{data} {}

 public:
  reference operator*() { return *data_->node->pkv; }
  pointer operator->() { return data_->node->pkv; }

  HashMapIterator& operator++() {
    while (data->st != End && data_->st != Busy)
      data_++;
    return *this;
  }

  HashMapIterator operator++(int) {
    HashMapIterator temp{*this};
    ++(*this);
    return temp;
  }

  auto operator<=>(const HashMapIterator& it) = default;

 private:
  NodeTable<Key, Value>* data_;
};

template <typename Key, typename Value, typename Hash>
class HashTable : private Hash {
 public:
  HashTable(size_t capacity = 13) : t_{capacity} {}
  HashTable(const HashTable& other) = default;
  HashTable(HashTable&& other) noexcept = default;
  ~HashTable() = default;

  HashTable& operator=(const HashTable& rhs) = default;
  HashTable& operator=(HashTable&& rhs) = default;

 public:
  using iterator = HashMapIterator<Key, Value>;

  Value& operator[](const Key& key);

  iterator begin() { return iterator(t_.node); }
  iterator end() { return iterator(t_.node + t_.capacity); }

  void insert(const Key& k, const Value& val, bool assign = false) {
    if (t_.size == t_.capacity)
      realloc();

    size_t index = hash(k), indexWrite;
    bool flagFindDelete = false;

    for (size_t i = 0; i != t_.capacity && t_.node[index].st != Free;
         ++i, index = (index + 1) % t_.capacity) {
      NodeTable& node = t_.node[index];

      if (!flagFindDelete && node.st == Delete) {
        indexWrite = index;
        flagFindDelete = true;
      } else if (node.st == Busy) {
        if (node.pkv->first() == k) {
          if (assign)
            node.reset({k, val});
          return;
        }
      }
    }
    if (!flagFindDelete)
      indexWrite = index;
    t_.node[indexWrite].reset({k, val});
    ++t_.size;
  }

  size_t size() const noexcept { return t_.size; }
  size_t capacity() const noexcept { return t_.capacity; }

  iterator erase(iterator first, iterator last) noexcept {
    for (; first != last; ++first) {
    }
  }

  iterator find(const Key& k) noexcept {
    size_t index = hash(k);
    ;
    for (size_t i = 0; i != size_ && t_.node[index].st != Free;
         ++i, index = (index + 1) % t_.capacity) {
      if (t_.node[i].pkv->first == k)
        return iterator(t_.node + index);
    }
    return end();
  };

  bool contains(const Key& k) const noexcept { return find() != end(); }

 private:
  size_t hash(const Key& k) const { return Hash::operator()(k) % t_.capacity; }

  void realloc() {
    HashTable temp{t_.capacity * 2};
    for (iterator first = begin(), last = end(); first != last; ++first)
      temp[first->first] = first->second;
    std::swap(t_, temp.t_);
  }

 private:
  DataHashTable<Key, Value> t_;
};

template <typename Key, typename Value, typename Hash = std::hash<Key>>
class HashMap {
 public:
  HashMap();
  HashMap(const HashMap& other);
  HashMap(HashMap&& other) noexcept;
  ~HashMap();

  HashMap& operator=(const HashMap& rhs);
  HashMap& operator=(HashMap&& rhs) noexcept;

 public:
  using iterator = HashMapIterator<Key>;

  Value& operator[](Key&& key);
  const Value& operator[](Key&& key) const;

  iterator begin();
  iterator end();

  Value& at();
  const Value& at() const;

  bool empty() const noexcept;

  void insert(const Value& val);
  void insert_or_assign(const Value& val);

  iterator erase(iterator first, iterator last) noexcept;

  iterator find(const Key& key) noexcept;

  bool contains(const Value& val) const noexcept;

 private:
  HashTable<Key, Value, Hash> ht_;
};

}  // namespace containers

#endif
