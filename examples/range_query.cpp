#include <interval_tree/interval_tree.hpp>

#include <iostream>
#include <vector>

using interval_tree::Interval;
using interval_tree::IntervalTree;

int main()
{
  IntervalTree<int, int> tree;

  std::vector<Interval<int, int>> intervals = {
      {0, 10, 1},
      {5, 15, 2},
      {20, 30, 3},
      {25, 40, 4}};

  tree.build(intervals);

  int a = 8;
  int b = 22;

  std::cout << "Overlap query [" << a << ", " << b << "]\n";

  auto hits = tree.query_overlap(a, b);

  for (const auto *it : hits)
  {
    std::cout << "[" << it->lo << ", " << it->hi << "] -> "
              << it->payload << "\n";
  }

  return 0;
}
