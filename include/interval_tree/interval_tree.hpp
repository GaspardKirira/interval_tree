#ifndef INTERVAL_TREE_INTERVAL_TREE_HPP
#define INTERVAL_TREE_INTERVAL_TREE_HPP

/**
 * @file interval_tree.hpp
 * @brief Interval tree for range queries and overlaps.
 *
 * This header provides a small, deterministic interval tree designed for:
 * - point queries: find all intervals that contain x
 * - range queries: find all intervals that overlap [a, b]
 *
 * Design:
 * - Immutable after build (fast queries, simple behavior).
 * - Centered interval tree:
 *   - choose a center pivot
 *   - store intervals that overlap the center in this node
 *   - recurse left for intervals strictly left of center
 *   - recurse right for intervals strictly right of center
 *
 * Complexity (typical):
 * - build: O(n log n) (sorting at nodes)
 * - query_point: O(log n + k)
 * - query_overlap: O(log n + k)
 * where k is the number of matches.
 */

#include <algorithm>
#include <cstddef>
#include <stdexcept>
#include <utility>
#include <vector>

namespace interval_tree
{
  /**
   * @brief Half-open/closed semantics are not enforced; this tree treats intervals as closed: [lo, hi].
   */
  template <typename T, typename Payload = void *>
  struct Interval
  {
    T lo{};
    T hi{};
    Payload payload{};

    /**
     * @brief Returns true if this interval contains x (closed interval).
     */
    bool contains(const T &x) const
    {
      return !(x < lo) && !(hi < x);
    }

    /**
     * @brief Returns true if this interval overlaps [a, b] (closed interval overlap).
     */
    bool overlaps(const T &a, const T &b) const
    {
      // overlap iff not (hi < a or b < lo)
      return !(hi < a) && !(b < lo);
    }
  };

  namespace detail
  {
    template <typename T, typename Payload>
    struct Node
    {
      T center{};
      std::vector<Interval<T, Payload>> by_lo;
      std::vector<Interval<T, Payload>> by_hi;

      Node *left = nullptr;
      Node *right = nullptr;
    };

    /**
     * @brief Validate interval bounds.
     */
    template <typename T>
    inline void validate_bounds(const T &lo, const T &hi)
    {
      if (hi < lo)
        throw std::runtime_error("interval_tree: invalid interval (hi < lo)");
    }

    /**
     * @brief Compute a center pivot from endpoints.
     *
     * We pick the median of all endpoints to keep the tree reasonably balanced.
     */
    template <typename T, typename Payload>
    inline T compute_center(const std::vector<Interval<T, Payload>> &items)
    {
      std::vector<T> pts;
      pts.reserve(items.size() * 2);

      for (const auto &it : items)
      {
        pts.push_back(it.lo);
        pts.push_back(it.hi);
      }

      const std::size_t mid = pts.size() / 2;
      std::nth_element(pts.begin(), pts.begin() + static_cast<std::ptrdiff_t>(mid), pts.end());
      return pts[mid];
    }

    /**
     * @brief Create node recursively.
     *
     * Memory model:
     * - Nodes are stored in a contiguous vector in IntervalTree.
     * - Child pointers point into that vector (stable after reserve growth, so we reserve upfront).
     */
    template <typename T, typename Payload>
    inline Node<T, Payload> *build_node(
        std::vector<Node<T, Payload>> &arena,
        const std::vector<Interval<T, Payload>> &items)
    {
      if (items.empty())
        return nullptr;

      arena.push_back(Node<T, Payload>{});
      Node<T, Payload> *n = &arena.back();

      n->center = compute_center(items);

      std::vector<Interval<T, Payload>> left_items;
      std::vector<Interval<T, Payload>> right_items;
      std::vector<Interval<T, Payload>> center_items;

      left_items.reserve(items.size());
      right_items.reserve(items.size());
      center_items.reserve(items.size());

      for (const auto &it : items)
      {
        if (it.hi < n->center)
        {
          left_items.push_back(it);
        }
        else if (n->center < it.lo)
        {
          right_items.push_back(it);
        }
        else
        {
          // overlaps center
          center_items.push_back(it);
        }
      }

      // Store center-overlapping intervals twice:
      // - sorted by lo asc for left-side point queries (x <= center)
      // - sorted by hi desc for right-side point queries (x >= center)
      n->by_lo = center_items;
      n->by_hi = center_items;

      std::sort(n->by_lo.begin(), n->by_lo.end(),
                [](const Interval<T, Payload> &a, const Interval<T, Payload> &b)
                {
                  if (a.lo < b.lo)
                    return true;
                  if (b.lo < a.lo)
                    return false;
                  return a.hi < b.hi;
                });

      std::sort(n->by_hi.begin(), n->by_hi.end(),
                [](const Interval<T, Payload> &a, const Interval<T, Payload> &b)
                {
                  if (b.hi < a.hi)
                    return true; // hi desc
                  if (a.hi < b.hi)
                    return false;
                  return a.lo < b.lo;
                });

      // Build children
      // Note: reserve is handled by caller to avoid pointer invalidation.
      n->left = build_node(arena, left_items);
      n->right = build_node(arena, right_items);

      return n;
    }

    template <typename T, typename Payload>
    inline void query_point_node(const Node<T, Payload> *n, const T &x,
                                 std::vector<const Interval<T, Payload> *> &out)
    {
      if (!n)
        return;

      if (x < n->center)
      {
        // For x left of center, scan by_lo until lo > x (then stop).
        for (const auto &it : n->by_lo)
        {
          if (x < it.lo)
            break;
          if (!(it.hi < x))
            out.push_back(&it);
        }
        query_point_node(n->left, x, out);
      }
      else if (n->center < x)
      {
        // For x right of center, scan by_hi until hi < x (then stop).
        for (const auto &it : n->by_hi)
        {
          if (it.hi < x)
            break;
          if (!(x < it.lo))
            out.push_back(&it);
        }
        query_point_node(n->right, x, out);
      }
      else
      {
        // x == center, every center interval matches.
        for (const auto &it : n->by_lo)
          out.push_back(&it);

        // Still possible matches in both subtrees if they contain center? No:
        // left subtree has hi < center, right subtree has lo > center, so none contains center.
      }
    }

    template <typename T, typename Payload>
    inline void query_overlap_node(const Node<T, Payload> *n, const T &a, const T &b,
                                   std::vector<const Interval<T, Payload> *> &out)
    {
      if (!n)
        return;

      // If range is entirely left
      if (b < n->center)
      {
        // Center-overlapping intervals can still overlap [a, b] if they reach into the left.
        // Use by_lo to stop early.
        for (const auto &it : n->by_lo)
        {
          if (b < it.lo)
            break;
          if (it.overlaps(a, b))
            out.push_back(&it);
        }
        query_overlap_node(n->left, a, b, out);
        return;
      }

      // If range is entirely right
      if (n->center < a)
      {
        // Use by_hi to stop early.
        for (const auto &it : n->by_hi)
        {
          if (it.hi < a)
            break;
          if (it.overlaps(a, b))
            out.push_back(&it);
        }
        query_overlap_node(n->right, a, b, out);
        return;
      }

      // Range straddles center: all center intervals overlap center, but may not overlap [a, b]
      // (example: [100, 200] overlaps center=150 but query [0, 10] would not happen here since it wouldn't straddle).
      for (const auto &it : n->by_lo)
      {
        if (it.overlaps(a, b))
          out.push_back(&it);
      }

      query_overlap_node(n->left, a, b, out);
      query_overlap_node(n->right, a, b, out);
    }

  } // namespace detail

  /**
   * @brief Immutable interval tree built from a set of intervals.
   *
   * Typical usage:
   * @code
   * interval_tree::IntervalTree<int, int> t;
   * t.build({
   *   {0, 10, 1},
   *   {5, 8,  2},
   *   {20, 30, 3}
   * });
   *
   * auto hits = t.query_point(6);
   * auto ov   = t.query_overlap(7, 22);
   * @endcode
   */
  template <typename T, typename Payload = void *>
  class IntervalTree
  {
  public:
    using interval_type = Interval<T, Payload>;

    /**
     * @brief Build from a list of intervals (replaces existing tree).
     * @throws std::runtime_error on invalid intervals.
     */
    void build(const std::vector<interval_type> &items)
    {
      clear();

      for (const auto &it : items)
        detail::validate_bounds(it.lo, it.hi);

      if (items.empty())
        return;

      // Reserve a safe upper bound for nodes:
      // In worst case, each node keeps at least 1 interval in center, so <= n nodes.
      arena_.reserve(items.size());

      root_ = detail::build_node(arena_, items);
    }

    /**
     * @brief Convenience: build from rvalue vector.
     */
    void build(std::vector<interval_type> &&items)
    {
      build(static_cast<const std::vector<interval_type> &>(items));
    }

    /**
     * @brief Return all intervals that contain x.
     *
     * The returned pointers are stable until the next build() or clear().
     */
    std::vector<const interval_type *> query_point(const T &x) const
    {
      std::vector<const interval_type *> out;
      detail::query_point_node(root_, x, out);
      return out;
    }

    /**
     * @brief Return all intervals that overlap [a, b].
     *
     * The query is treated as closed interval overlap.
     * @throws std::runtime_error if b < a.
     */
    std::vector<const interval_type *> query_overlap(const T &a, const T &b) const
    {
      detail::validate_bounds(a, b);

      std::vector<const interval_type *> out;
      detail::query_overlap_node(root_, a, b, out);
      return out;
    }

    /**
     * @brief True if tree has no intervals.
     */
    bool empty() const
    {
      return root_ == nullptr;
    }

    /**
     * @brief Remove all nodes and intervals.
     */
    void clear()
    {
      arena_.clear();
      root_ = nullptr;
    }

  private:
    std::vector<detail::Node<T, Payload>> arena_;
    const detail::Node<T, Payload> *root_ = nullptr;
  };

} // namespace interval_tree

#endif // INTERVAL_TREE_INTERVAL_TREE_HPP
