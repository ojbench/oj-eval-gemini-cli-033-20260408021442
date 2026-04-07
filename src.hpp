#ifndef SJTU_LIST_HPP
#define SJTU_LIST_HPP

#include <cstddef>
#include <stdexcept>
#include <new>

namespace sjtu {

template <typename T> class list {
protected:
  struct node {
    node *prev;
    node *next;
    alignas(T) unsigned char data[sizeof(T)];

    node() : prev(nullptr), next(nullptr) {}
    node(const T &val) : prev(nullptr), next(nullptr) {
      new (data) T(val);
    }
    void destroy() {
      reinterpret_cast<T*>(data)->~T();
    }
    T* get_data() { return reinterpret_cast<T*>(data); }
    const T* get_data() const { return reinterpret_cast<const T*>(data); }
  };

  node *head;
  node *tail;
  size_t sz;

  node *insert(node *pos, node *cur) {
    cur->prev = pos->prev;
    cur->next = pos;
    pos->prev->next = cur;
    pos->prev = cur;
    sz++;
    return cur;
  }

  node *erase(node *pos) {
    pos->prev->next = pos->next;
    pos->next->prev = pos->prev;
    sz--;
    return pos;
  }

public:
  class const_iterator;
  class iterator {
    friend class list<T>;
    friend class const_iterator;
  private:
    node *ptr;
    const list<T> *lst;

  public:
    iterator(node *p = nullptr, const list<T> *l = nullptr) : ptr(p), lst(l) {}

    iterator operator++(int) {
      if (!ptr || !ptr->next) throw std::runtime_error("invalid iterator");
      iterator tmp = *this;
      ptr = ptr->next;
      return tmp;
    }
    iterator &operator++() {
      if (!ptr || !ptr->next) throw std::runtime_error("invalid iterator");
      ptr = ptr->next;
      return *this;
    }
    iterator operator--(int) {
      if (!ptr || !ptr->prev || !ptr->prev->prev) throw std::runtime_error("invalid iterator");
      iterator tmp = *this;
      ptr = ptr->prev;
      return tmp;
    }
    iterator &operator--() {
      if (!ptr || !ptr->prev || !ptr->prev->prev) throw std::runtime_error("invalid iterator");
      ptr = ptr->prev;
      return *this;
    }

    T &operator*() const {
      if (!ptr || !ptr->next || !ptr->prev) throw std::runtime_error("invalid iterator");
      return *(ptr->get_data());
    }
    T *operator->() const noexcept {
      return ptr->get_data();
    }

    bool operator==(const iterator &rhs) const {
      return ptr == rhs.ptr;
    }
    bool operator==(const const_iterator &rhs) const {
      return ptr == rhs.ptr;
    }
    bool operator!=(const iterator &rhs) const {
      return ptr != rhs.ptr;
    }
    bool operator!=(const const_iterator &rhs) const {
      return ptr != rhs.ptr;
    }
  };

  class const_iterator {
    friend class list<T>;
    friend class iterator;
  private:
    node *ptr;
    const list<T> *lst;

  public:
    const_iterator(node *p = nullptr, const list<T> *l = nullptr) : ptr(p), lst(l) {}
    const_iterator(const iterator &other) : ptr(other.ptr), lst(other.lst) {}

    const_iterator operator++(int) {
      if (!ptr || !ptr->next) throw std::runtime_error("invalid iterator");
      const_iterator tmp = *this;
      ptr = ptr->next;
      return tmp;
    }
    const_iterator &operator++() {
      if (!ptr || !ptr->next) throw std::runtime_error("invalid iterator");
      ptr = ptr->next;
      return *this;
    }
    const_iterator operator--(int) {
      if (!ptr || !ptr->prev || !ptr->prev->prev) throw std::runtime_error("invalid iterator");
      const_iterator tmp = *this;
      ptr = ptr->prev;
      return tmp;
    }
    const_iterator &operator--() {
      if (!ptr || !ptr->prev || !ptr->prev->prev) throw std::runtime_error("invalid iterator");
      ptr = ptr->prev;
      return *this;
    }

    const T &operator*() const {
      if (!ptr || !ptr->next || !ptr->prev) throw std::runtime_error("invalid iterator");
      return *(ptr->get_data());
    }
    const T *operator->() const noexcept {
      return ptr->get_data();
    }

    bool operator==(const iterator &rhs) const {
      return ptr == rhs.ptr;
    }
    bool operator==(const const_iterator &rhs) const {
      return ptr == rhs.ptr;
    }
    bool operator!=(const iterator &rhs) const {
      return ptr != rhs.ptr;
    }
    bool operator!=(const const_iterator &rhs) const {
      return ptr != rhs.ptr;
    }
  };

  list() {
    head = new node();
    tail = new node();
    head->next = tail;
    tail->prev = head;
    sz = 0;
  }
  list(const list &other) {
    head = new node();
    tail = new node();
    head->next = tail;
    tail->prev = head;
    sz = 0;
    for (node *p = other.head->next; p != other.tail; p = p->next) {
      push_back(*(p->get_data()));
    }
  }
  virtual ~list() {
    clear();
    delete head;
    delete tail;
  }
  list &operator=(const list &other) {
    if (this == &other) return *this;
    clear();
    for (node *p = other.head->next; p != other.tail; p = p->next) {
      push_back(*(p->get_data()));
    }
    return *this;
  }

  const T &front() const {
    if (empty()) throw std::runtime_error("container is empty");
    return *(head->next->get_data());
  }
  const T &back() const {
    if (empty()) throw std::runtime_error("container is empty");
    return *(tail->prev->get_data());
  }
  T &front() {
    if (empty()) throw std::runtime_error("container is empty");
    return *(head->next->get_data());
  }
  T &back() {
    if (empty()) throw std::runtime_error("container is empty");
    return *(tail->prev->get_data());
  }

  iterator begin() {
    return iterator(head->next, this);
  }
  const_iterator cbegin() const {
    return const_iterator(head->next, this);
  }
  iterator end() {
    return iterator(tail, this);
  }
  const_iterator cend() const {
    return const_iterator(tail, this);
  }

  virtual bool empty() const {
    return sz == 0;
  }
  virtual size_t size() const {
    return sz;
  }

  virtual void clear() {
    node *p = head->next;
    while (p != tail) {
      node *tmp = p;
      p = p->next;
      tmp->destroy();
      delete tmp;
    }
    head->next = tail;
    tail->prev = head;
    sz = 0;
  }

  virtual iterator insert(iterator pos, const T &value) {
    if (pos.lst != this) throw std::runtime_error("invalid iterator");
    node *cur = new node(value);
    insert(pos.ptr, cur);
    return iterator(cur, this);
  }

  virtual iterator erase(iterator pos) {
    if (pos.lst != this || pos.ptr == tail || pos.ptr == head) throw std::runtime_error("invalid iterator");
    node *nxt = pos.ptr->next;
    erase(pos.ptr);
    pos.ptr->destroy();
    delete pos.ptr;
    return iterator(nxt, this);
  }

  void push_back(const T &value) {
    insert(tail, new node(value));
  }
  void pop_back() {
    if (empty()) throw std::runtime_error("container is empty");
    node *p = tail->prev;
    erase(p);
    p->destroy();
    delete p;
  }
  void push_front(const T &value) {
    insert(head->next, new node(value));
  }
  void pop_front() {
    if (empty()) throw std::runtime_error("container is empty");
    node *p = head->next;
    erase(p);
    p->destroy();
    delete p;
  }
};

} // namespace sjtu

#endif // SJTU_LIST_HPP