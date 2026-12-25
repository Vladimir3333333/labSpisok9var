#include <cstddef>
#include <initializer_list>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

#include "tlist.h"

#include <gtest.h>

namespace
{
  template <typename T>
  TList<T> makeList(std::initializer_list<T> values)
  {
    TList<T> list;
    for (const T& value : values)
      list.pushBack(value);
    return list;
  }

  template <typename T>
  std::vector<T> toVector(const TList<T>& list)
  {
    std::vector<T> result;
    for (const ListNode<T>* node = list.head(); node != nullptr; node = node->next)
      result.push_back(node->value);
    return result;
  }


  template <typename T>
  ListNode<T>* makeRawList(std::initializer_list<T> values)
  {
    ListNode<T>* head = nullptr;
    ListNode<T>** tail = &head;
    try
    {
      for (const T& value : values)
      {
        *tail = new ListNode<T>(value);
        tail = &((*tail)->next);
      }
    }
    catch (...)
    {
      while (head != nullptr)
      {
        ListNode<T>* next = head->next;
        delete head;
        head = next;
      }
      throw;
    }
    return head;
  }

  template <typename T>
  void deleteRawList(ListNode<T>* node) noexcept
  {
    while (node != nullptr)
    {
      ListNode<T>* next = node->next;
      delete node;
      node = next;
    }
  }

  template <typename T>
  std::vector<T> rawToVector(const ListNode<T>* head)
  {
    std::vector<T> result;
    for (const ListNode<T>* node = head; node != nullptr; node = node->next)
      result.push_back(node->value);
    return result;
  }

  template <typename T>
  std::vector<const ListNode<T>*> rawNodePointers(const ListNode<T>* head)
  {
    std::vector<const ListNode<T>*> result;
    for (const ListNode<T>* node = head; node != nullptr; node = node->next)
      result.push_back(node);
    return result;
  }

  //считает живые объекты, чтобы проверить освобождение узлов списком.
  struct Tracked
  {
    inline static int alive = 0;

    int value;

    explicit Tracked(int value = 0) : value(value)
    {
      ++alive;
    }

    Tracked(const Tracked& other) : value(other.value)
    {
      ++alive;
    }

    Tracked(Tracked&& other) noexcept : value(other.value)
    {
      ++alive;
    }

    ~Tracked()
    {
      --alive;
    }
  };
}

//обычные операции списка

TEST(TList, empty_list_has_zero_size_and_front_throws)
{
  TList<int> list;

  EXPECT_TRUE(list.empty());
  EXPECT_EQ(nullptr, list.head());
  EXPECT_EQ(size_t(0), list.size());

  EXPECT_THROW(list.front(), std::out_of_range);
  EXPECT_THROW(static_cast<const TList<int>&>(list).front(), std::out_of_range);
  EXPECT_THROW(list.popFront(), std::out_of_range);
}

TEST(TList, push_front_and_push_back_build_the_expected_order)
{
  TList<int> list;
  list.pushBack(1);
  ListNode<int>* first = list.head();
  list.pushBack(2);
  list.pushBack(3);

  EXPECT_EQ(first, list.head());
  EXPECT_EQ(std::vector<int>({ 1, 2, 3 }), toVector(list));

  list.pushFront(0);
  list.pushFront(-1);

  EXPECT_EQ(std::vector<int>({ -1, 0, 1, 2, 3 }), toVector(list));
  EXPECT_EQ(-1, list.front());
  EXPECT_EQ(size_t(5), list.size());
  ASSERT_NE(nullptr, list.find(3));
  EXPECT_EQ(nullptr, list.find(3)->next);
}

TEST(TList, pop_front_removes_first_node_until_list_is_empty)
{
  TList<int> list = makeList<int>({ 1, 2, 3 });
  ListNode<int>* second = list.head()->next;

  list.front() = 10;
  EXPECT_EQ(10, list.head()->value);
  list.front() = 2;

  list.popFront();

  EXPECT_EQ(second, list.head());
  EXPECT_EQ(2, list.front());
  EXPECT_EQ(std::vector<int>({ 2, 3 }), toVector(list));

  list.popFront();
  list.popFront();

  EXPECT_TRUE(list.empty());
  EXPECT_EQ(nullptr, list.head());
  EXPECT_EQ(size_t(0), list.size());
  EXPECT_THROW(list.popFront(), std::out_of_range);
  EXPECT_THROW(list.front(), std::out_of_range);
}

TEST(TList, find_insert_after_and_erase_after_change_links)
{
  TList<int> list = makeList<int>({ 1, 2, 2, 4 });
  ListNode<int>* firstTwo = list.head()->next;

  EXPECT_EQ(firstTwo, list.find(2));
  EXPECT_EQ(nullptr, list.find(3));

  ListNode<int>* inserted = list.insertAfter(firstTwo, 3);
  EXPECT_EQ(inserted, firstTwo->next);
  EXPECT_EQ(3, inserted->value);
  EXPECT_EQ(std::vector<int>({ 1, 2, 3, 2, 4 }), toVector(list));

  ListNode<int>* following = list.eraseAfter(firstTwo);
  EXPECT_EQ(2, following->value);
  EXPECT_EQ(following, firstTwo->next);
  EXPECT_EQ(std::vector<int>({ 1, 2, 2, 4 }), toVector(list));

  ListNode<int>* last = list.find(4);
  EXPECT_EQ(nullptr, list.eraseAfter(last));
  EXPECT_EQ(last, list.find(4));
  EXPECT_EQ(size_t(4), list.size());

  EXPECT_THROW(list.insertAfter(nullptr, 0), std::invalid_argument);
  EXPECT_THROW(list.eraseAfter(nullptr), std::invalid_argument);
}

TEST(TList, copy_constructor_creates_deep_independent_copy)
{
  TList<int> source = makeList<int>({ 1, 2, 3 });
  TList<int> copy(source);

  EXPECT_EQ(source, copy);
  EXPECT_EQ(std::vector<int>({ 1, 2, 3 }), toVector(copy));
  ASSERT_NE(nullptr, copy.head());
  EXPECT_NE(source.head(), copy.head());

  const std::vector<const ListNode<int>*> sourceNodes = rawNodePointers(source.head());
  const std::vector<const ListNode<int>*> copyNodes = rawNodePointers(copy.head());
  ASSERT_EQ(sourceNodes.size(), copyNodes.size());
  for (size_t i = 0; i < sourceNodes.size(); ++i)
    EXPECT_NE(sourceNodes[i], copyNodes[i]);

  copy.front() = 100;
  EXPECT_EQ(100, copy.head()->value);
  EXPECT_EQ(1, source.head()->value);
  EXPECT_NE(source, copy);
}

TEST(TList, copy_assignment_replaces_target_and_is_self_safe)
{
  TList<int> source = makeList<int>({ 1, 2, 3 });
  TList<int> target = makeList<int>({ 9, 8, 7, 6 });

  target = source;

  EXPECT_EQ(source, target);
  EXPECT_EQ(std::vector<int>({ 1, 2, 3 }), toVector(target));
  EXPECT_NE(source.head(), target.head());

  target.front() = 50;
  EXPECT_EQ(1, source.head()->value);
  EXPECT_EQ(std::vector<int>({ 50, 2, 3 }), toVector(target));

  TList<int>& alias = target;
  alias = target;
  EXPECT_EQ(std::vector<int>({ 50, 2, 3 }), toVector(target));
}

TEST(TList, move_constructor_and_move_assignment_transfer_nodes)
{
  TList<int> source = makeList<int>({ 1, 2, 3 });
  ListNode<int>* originalHead = source.head();

  TList<int> moved(std::move(source));

  EXPECT_EQ(originalHead, moved.head());
  EXPECT_EQ(std::vector<int>({ 1, 2, 3 }), toVector(moved));
  EXPECT_TRUE(source.empty());
  EXPECT_EQ(nullptr, source.head());

  TList<int> target = makeList<int>({ 9, 8 });
  target = std::move(moved);

  EXPECT_EQ(originalHead, target.head());
  EXPECT_EQ(std::vector<int>({ 1, 2, 3 }), toVector(target));
  EXPECT_TRUE(moved.empty());
  EXPECT_EQ(nullptr, moved.head());

  source.pushBack(7);
  moved.pushFront(6);
  EXPECT_EQ(std::vector<int>({ 7 }), toVector(source));
  EXPECT_EQ(std::vector<int>({ 6 }), toVector(moved));
}

TEST(TList, comparison_and_output_use_values_in_order)
{
  TList<int> lhs = makeList<int>({ 1, 2, 3 });
  TList<int> same = makeList<int>({ 1, 2, 3 });
  TList<int> reversed = makeList<int>({ 3, 2, 1 });

  EXPECT_NE(lhs.head(), same.head());
  EXPECT_EQ(lhs, same);
  EXPECT_FALSE(lhs != same);
  EXPECT_NE(lhs, reversed);
  EXPECT_NE(lhs, makeList<int>({ 1, 2 }));

  std::ostringstream output;
  output << lhs;
  EXPECT_EQ("1 2 3", output.str());

  TList<int> empty;
  std::ostringstream emptyOutput;
  emptyOutput << empty;
  EXPECT_EQ("", emptyOutput.str());
}

TEST(TListLifetime, clear_and_destructor_destroy_every_node)
{
  ASSERT_EQ(0, Tracked::alive);

  {
    TList<Tracked> list;
    list.pushBack(Tracked(1));
    list.pushBack(Tracked(2));
    ASSERT_EQ(2, Tracked::alive);

    list.clear();
    EXPECT_TRUE(list.empty());
    EXPECT_EQ(0, Tracked::alive);

    list.pushFront(Tracked(3));
    ASSERT_EQ(1, Tracked::alive);
  }

  EXPECT_EQ(0, Tracked::alive);
}

//Инверсия

TEST(ReverseList, empty_and_single_node_are_handled)
{
  EXPECT_EQ(nullptr, reverseList<int>(nullptr));

  ListNode<int>* only = makeRawList<int>({ 7 });
  ListNode<int>* result = reverseList(only);

  ASSERT_EQ(only, result);
  ASSERT_NE(nullptr, result);
  EXPECT_EQ(7, result->value);
  EXPECT_EQ(nullptr, result->next);

  deleteRawList(result);
}

TEST(ReverseList, reverses_multiple_nodes_in_place)
{
  ListNode<int>* head = makeRawList<int>({ 1, 2, 3, 4, 5 });
  const std::vector<const ListNode<int>*> original = rawNodePointers(head);

  ListNode<int>* result = reverseList(head);

  EXPECT_EQ(std::vector<int>({ 5, 4, 3, 2, 1 }), rawToVector(result));
  ASSERT_EQ(size_t(5), original.size());

  EXPECT_EQ(original[4], result);
  EXPECT_EQ(original[3], original[4]->next);
  EXPECT_EQ(original[2], original[3]->next);
  EXPECT_EQ(original[1], original[2]->next);
  EXPECT_EQ(original[0], original[1]->next);
  EXPECT_EQ(nullptr, original[0]->next);

  deleteRawList(result);
}

TEST(ReverseList, reverses_duplicates_for_non_arithmetic_type)
{
  ListNode<std::string>* head = makeRawList<std::string>({ "a", "b", "a", "c" });

  ListNode<std::string>* result = reverseList(head);

  EXPECT_EQ(std::vector<std::string>({ "c", "a", "b", "a" }), rawToVector(result));

  deleteRawList(result);
}

TEST(ReverseList, second_reversal_restores_order_and_links)
{
  ListNode<int>* originalHead = makeRawList<int>({ 10, 20, 30, 40 });
  const std::vector<const ListNode<int>*> nodes = rawNodePointers(originalHead);

  ListNode<int>* reversed = reverseList(originalHead);
  ASSERT_EQ(nodes[3], reversed);

  ListNode<int>* restored = reverseList(reversed);

  EXPECT_EQ(originalHead, restored);
  ASSERT_EQ(size_t(4), nodes.size());
  EXPECT_EQ(nodes[1], nodes[0]->next);
  EXPECT_EQ(nodes[2], nodes[1]->next);
  EXPECT_EQ(nodes[3], nodes[2]->next);
  EXPECT_EQ(nullptr, nodes[3]->next);
  EXPECT_EQ(std::vector<int>({ 10, 20, 30, 40 }), rawToVector(restored));

  deleteRawList(restored);
}

//Инверсия через метод TList::reverse

TEST(TListReverse, handles_empty_single_and_multiple_elements)
{
  TList<int> empty;
  empty.reverse();
  EXPECT_TRUE(empty.empty());
  EXPECT_EQ(nullptr, empty.head());

  TList<int> single = makeList<int>({ 7 });
  ListNode<int>* singleHead = single.head();
  single.reverse();
  EXPECT_EQ(singleHead, single.head());
  EXPECT_EQ(7, single.front());
  EXPECT_EQ(nullptr, single.head()->next);

  TList<int> list = makeList<int>({ 1, 2, 3, 4 });
  const std::vector<const ListNode<int>*> nodes = rawNodePointers(list.head());

  list.reverse();

  EXPECT_EQ(std::vector<int>({ 4, 3, 2, 1 }), toVector(list));
  ASSERT_EQ(size_t(4), nodes.size());
  EXPECT_EQ(nodes[3], list.head());
  EXPECT_EQ(nodes[2], list.head()->next);
  EXPECT_EQ(nodes[1], list.head()->next->next);
  EXPECT_EQ(nodes[0], list.head()->next->next->next);
  EXPECT_EQ(nullptr, list.head()->next->next->next->next);
  EXPECT_EQ(size_t(4), list.size());
}

TEST(TListReverse, second_reverse_restores_nodes_and_list_stays_operable)
{
  TList<int> list = makeList<int>({ 1, 2, 3 });
  ListNode<int>* originalHead = list.head();
  const std::vector<const ListNode<int>*> originalNodes = rawNodePointers(list.head());

  list.reverse();
  EXPECT_EQ(std::vector<int>({ 3, 2, 1 }), toVector(list));
  list.reverse();

  EXPECT_EQ(originalHead, list.head());
  EXPECT_EQ(std::vector<int>({ 1, 2, 3 }), toVector(list));
  EXPECT_EQ(originalNodes, rawNodePointers(list.head()));

  list.popFront();
  list.pushBack(10);
  list.pushFront(0);
  list.reverse();

  EXPECT_EQ(std::vector<int>({ 10, 3, 2, 0 }), toVector(list));
  EXPECT_EQ(nullptr, list.find(0)->next);
}

TEST(TListReverse, long_list_is_reversed_iteratively_without_recursion)
{
  TList<int> list;
  const int count = 100000;
  for (int value = 0; value < count; ++value)
    list.pushFront(value);

  list.reverse();

  ASSERT_EQ(size_t(count), list.size());
  int expected = 0;
  const ListNode<int>* last = nullptr;
  for (const ListNode<int>* node = list.head(); node != nullptr; node = node->next)
  {
    ASSERT_EQ(expected, node->value);
    ++expected;
    last = node;
  }
  EXPECT_EQ(count, expected);
  ASSERT_NE(nullptr, last);
  EXPECT_EQ(count - 1, last->value);
  EXPECT_EQ(nullptr, last->next);
}
