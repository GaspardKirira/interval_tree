#include <interval_tree/interval_tree.hpp>

#include <iostream>
#include <vector>

using interval_tree::Interval;
using interval_tree::IntervalTree;

int main()
{
  IntervalTree<int, std::string> bookings;

  std::vector<Interval<int, std::string>> slots = {
      {9, 11, "Meeting"},
      {13, 14, "Lunch"},
      {15, 17, "Work session"}};

  bookings.build(slots);

  int time = 10;

  std::cout << "Checking bookings at " << time << ":00\n";

  auto hits = bookings.query_point(time);

  if (hits.empty())
  {
    std::cout << "Free\n";
  }
  else
  {
    for (const auto *it : hits)
    {
      std::cout << "Busy: " << it->payload
                << " [" << it->lo << ", " << it->hi << "]\n";
    }
  }

  return 0;
}
