#include <interval_tree/interval_tree.hpp>

#include <iostream>
#include <vector>

using interval_tree::Interval;
using interval_tree::IntervalTree;

int main()
{
  IntervalTree<int, std::string> tree;

  std::vector<Interval<int, std::string>> intervals = {
      {0, 10, "A"},
      {5, 15, "B"},
      {20, 30, "C"},
      {25, 40, "D"}};

  tree.build(intervals);

  std::cout << "Point query: x = 7\n";

  auto hits = tree.query_point(7);

  for (const auto *it : hits)
  {
    std::cout << "interval [" << it->lo << ", " << it->hi << "] -> "
              << it->payload << "\n";
  }

  return 0;
}
