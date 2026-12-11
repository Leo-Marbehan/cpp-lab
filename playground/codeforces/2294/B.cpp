/**
 * https://codeforces.com/problemset/problem/2294/B
 *
 * We are starting at 0 on an infinite number line. We are trying to reach a point $x$ on exactly $k$
 * moves. We can move only towards the left, by increasing by either $1$, $2$, or $3$ units. We can never
 * make the same move twice in a row.
 *
 * We want to determine if it is possible to reach the point $x$ in exactly $k$ moves.
 *
 * We can think of pairs of moves. We can either move, in a row, independently of the order,
 * $1$ and $2$, $1$ and $3$, or $2$ and $3$. The sum of each of these pairs is either $3$, $4$, or $5$.
 *
 * Let's try to first see how close it's possible to get with $l = k / 2$ jumps of either $3$, $4$, or $5$.
 * First, we can see approximately that if $l < x / 5$, we cannot reach $x$. Similarly, if $l > x / 3$, we
 * cannot reach $x$. If $l$ is between $x / 5$ and $x / 3$, we can reach $x$ by using a combination of $3$,
 * $4$, and $5$ jumps.
 *
 * We notice that if we first chain together $n_1$ jumps of $3$, then $n_2$ jumps of $4$, and finally $n_3$
 * jumps of $5$, we can reach any point up to $2$ units away. We can then add a final jump of either $1$, $2$, or $3$
 * and we can inverse the previous $n_i$ pairs recursively to avoid any repeated jumps.
 *
 * Let's figure out the exact limits now. We can see that the minimum number $x$ we can reach in $k$ moves is $3 * k /
 * 2$ if $k$ is even, and $3 * (k - 1) / 2 + 1$ if $k$ is odd.
 *
 * Similarly, the maximum number $x$ we can reach in $k$ moves is $5 * k / 2$ if $k$ is even, and $5 * (k - 1) / 2 + 3$
 * if $k$ is odd.
 *
 * Any intermediary $x$ between those two bounds can be reached by using our previously described method of chaining
 * together pairs of jumps and then adding a final jump of either $1$, $2$, or $3$. We can prove that by taking the
 * smallest $x$ we can reach with $k$ moves, and then increasing first the $2$s to $3$s, then the $1$s to $2$s, and
 * we'll eventually reach any $x$ between the minimum and maximum bounds without creating any repeated jumps.
 *
 * $x$ and $k$ can grow to about $10^9$, so we need to use $long long int$ to avoid overflow, especially when
 * calculating the maximum $x$ we can reach in $k$ moves.
 *
 * Verdict: Accepted
 */

#include <iostream>

int main() {
  long long int t = 0;

  constexpr int min_jump = 1;
  constexpr int max_jump = 3;

  constexpr int min_pair = 3;
  constexpr int max_pair = 5;

  std::cin >> t;

  for (int test_case = 0; test_case < t; ++test_case) {
    long long int x = 0;
    long long int k = 0;

    std::cin >> x;
    std::cin >> k;

    long long int min_x = 0;
    long long int max_x = 0;

    if (k % 2 == 0) {
      min_x = min_pair * k / 2;
      max_x = max_pair * k / 2;
    } else {
      min_x = (min_pair * (k - 1) / 2) + min_jump;
      max_x = (max_pair * (k - 1) / 2) + max_jump;
    }

    if (x >= min_x && x <= max_x) {
      std::cout << "YES\n";
    } else {
      std::cout << "NO\n";
    }
  }

  return 0;
}
