//односвязный линейный список
#ifndef TLIST_H
#define TLIST_H
#include <cstddef>
#include <ostream>
#include <stdexcept>
#include <utility>

template <typename T>
struct ListNode
{
  T value;
  ListNode* next;

  explicit ListNode(const T& value, ListNode* next = nullptr)
    : value(value), next(next)
  {
  }

  explicit ListNode(T&& value, ListNode* next = nullptr)
    : value(std::move(value)), next(next)
  {
  }
};

template <typename T>
ListNode<T>* reverseList(ListNode<T>* head) noexcept
{
  ListNode<T>* previous = nullptr;

  while (head != nullptr)
  {
    ListNode<T>* next = head->next;
    head->next = previous;
    previous = head;
    head = next;
  }

  return previous;
}

template <typename T>
class TList
{
public:
  using Node = ListNode<T>;

private:
  Node* head_;

  static void deleteNodes(Node* node) noexcept
  {
    while (node != nullptr)
    {
      Node* next = node->next;
      delete node;
      node = next;
    }
  }

  // копирует other в пустой *this, если возникает ошибка при копировании, тогда все созданные узлы удалятся и список останется пустым
  void copyFrom(const TList& other)
  {
    Node* tail = nullptr;
    try
    {
      for (const Node* source = other.head_; source != nullptr; source = source->next)
      {
        Node* node = new Node(source->value);
        if (tail == nullptr)
          head_ = node;
        else
          tail->next = node;
        tail = node;
      }
    }
    catch (...)
    {
      deleteNodes(head_);
      head_ = nullptr;
      throw;
    }
  }

 
  //узел создаётся до вызова, поэтому при нехватке памяти список не меняется
  void appendNode(Node* node) noexcept
  {
    if (head_ == nullptr)
    {
      head_ = node;
      return;
    }

    Node* last = head_;
    while (last->next != nullptr)
      last = last->next;
    last->next = node;
  }

public:
  TList() noexcept : head_(nullptr)
  {
  }

  //глубокое копирование
  TList(const TList& other) : head_(nullptr)
  {
    copyFrom(other);
  }
  TList(TList&& other) noexcept : head_(other.head_)
  {
    other.head_ = nullptr;
  }

  ~TList()
  {
    deleteNodes(head_);
  }

  // Копирующее присваивание copy and swap
  TList& operator=(const TList& other)
  {
    if (this != &other)
    {
      TList copy(other);
      swap(copy);
    }
    return *this;
  }

  //перемещающее присваивание
  TList& operator=(TList&& other) noexcept
  {
    if (this != &other)
    {
      deleteNodes(head_);
      head_ = other.head_;
      other.head_ = nullptr;
    }
    return *this;
  }

  void swap(TList& other) noexcept
  {
    std::swap(head_, other.head_);
  }

  bool empty() const noexcept
  {
    return head_ == nullptr;
  }

  Node* head() noexcept
  {
    return head_;
  }

  const Node* head() const noexcept
  {
    return head_;
  }


  size_t size() const noexcept
  {
    size_t count = 0;
    for (const Node* node = head_; node != nullptr; node = node->next)
      ++count;
    return count;
  }

  void clear() noexcept
  {
    deleteNodes(head_);
    head_ = nullptr;
  }

  T& front()
  {
    if (head_ == nullptr)
      throw std::out_of_range("TList::front: list is empty");
    return head_->value;
  }

  const T& front() const
  {
    if (head_ == nullptr)
      throw std::out_of_range("TList::front: list is empty");
    return head_->value;
  }

  void pushFront(const T& value)
  {
    head_ = new Node(value, head_);
  }

  void pushFront(T&& value)
  {
    head_ = new Node(std::move(value), head_);
  }

  //вставка в конец 
  void pushBack(const T& value)
  {
    appendNode(new Node(value));
  }

  void pushBack(T&& value)
  {
    appendNode(new Node(std::move(value)));
  }

  void popFront()
  {
    if (head_ == nullptr)
      throw std::out_of_range("TList::popFront: list is empty");

    Node* first = head_;
    head_ = first->next;
    delete first;
  }

  Node* find(const T& value)
  {
    for (Node* node = head_; node != nullptr; node = node->next)
      if (node->value == value)
        return node;
    return nullptr;
  }

  const Node* find(const T& value) const
  {
    for (const Node* node = head_; node != nullptr; node = node->next)
      if (node->value == value)
        return node;
    return nullptr;
  }

  Node* insertAfter(Node* position, const T& value)
  {
    if (position == nullptr)
      throw std::invalid_argument("TList::insertAfter: position is null");

    Node* node = new Node(value, position->next);
    position->next = node;
    return node;
  }

  Node* insertAfter(Node* position, T&& value)
  {
    if (position == nullptr)
      throw std::invalid_argument("TList::insertAfter: position is null");

    Node* node = new Node(std::move(value), position->next);
    position->next = node;
    return node;
  }

  Node* eraseAfter(Node* position)
  {
    if (position == nullptr)
      throw std::invalid_argument("TList::eraseAfter: position is null");

    Node* erased = position->next;
    if (erased == nullptr)
      return nullptr;

    position->next = erased->next;
    delete erased;
    return position->next;
  }

  //инверсия всего списка за один проход. Ссылки next переставляются так, что бывший последний узел становится первым
  void reverse() noexcept
  {
    head_ = reverseList(head_);
  }

  //сравнение значений по каждому элементу
  bool operator==(const TList& other) const
  {
    const Node* lhs = head_;
    const Node* rhs = other.head_;
    while (lhs != nullptr && rhs != nullptr)
    {
      if (!(lhs->value == rhs->value))
        return false;
      lhs = lhs->next;
      rhs = rhs->next;
    }
    return lhs == nullptr && rhs == nullptr;
  }

  bool operator!=(const TList& other) const
  {
    return !(*this == other);
  }

 
  friend std::ostream& operator<<(std::ostream& os, const TList& list)
  {
    for (const Node* node = list.head_; node != nullptr; node = node->next)
    {
      if (node != list.head_)
        os << ' ';
      os << node->value;
    }
    return os;
  }

  friend void swap(TList& lhs, TList& rhs) noexcept
  {
    lhs.swap(rhs);
  }
};

#endif
