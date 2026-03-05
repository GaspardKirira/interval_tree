#include <interval_tree/interval_tree.hpp>

#include <cassert>
#include <iostream>
#include <vector>

using interval_tree::Interval;
using interval_tree::IntervalTree;

void test_point_query()
{
  IntervalTree<int, int> tree;

  std::vector<Interval<int, int>> items = {
      {0, 10, 1},
      {5, 15, 2},
      {20, 30, 3}};

  tree.build(items);

  auto hits = tree.query_point(7);

  // 0-10 and 5-15
  assert(hits.size() == 2);
}

void test_overlap_query()
{
  IntervalTree<int, int> tree;

  std::vector<Interval<int, int>> items = {
      {0, 10, 1},
      {5, 15, 2},
      {20, 30, 3}};

  tree.build(items);

  auto hits = tree.query_overlap(8, 22);

  // overlaps: [0,10], [5,15], [20,30]
  assert(hits.size() == 3);
}

void test_empty_tree()
{
  IntervalTree<int, int> tree;

  auto hits = tree.query_point(5);

  assert(hits.empty());
}

void test_single_interval()
{
  IntervalTree<int, int> tree;

  tree.build({{10, 20, 1}});

  auto hits = tree.query_point(15);

  assert(hits.size() == 1);
}

int main()
{
  test_point_query();
  test_overlap_query();
  test_empty_tree();
  test_single_interval();

  std::cout << "interval_tree tests passed\n";
}
