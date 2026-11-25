/**
 * https://codeforces.com/contest/2290/problem/E
 *
 * There are n piles of stones in a row. The i-th pile contains a_i stones. We
 * are given an integer k.
 *
 * Alice and Bob play a game. Alice plays first. In each turn, the player can choose
 * a pile and remove one stone from it. After a player removes a stone, one stone is
 * added to the k piles before it (i.e. with a smaller index), or up to the first pile i
 * if there are fewer than k piles before it.
 *
 * The player who cannot make a move loses the game.
 *
 * We need to determine who will win the game if both players play optimally.
 *
 * What we can already say is that for a given pile, all its stones will be removed
 * and the k piles before it will be incremented by 1 for each stone removed, independently
 * of the order in which the stones are removed.
 *
 * The only complexity resides in the fact that this increment of the k piles before
 * causes a chain reaction that can affect the piles before those k piles, and so on.
 *
 * However, since nothing depends on the order in which the stones are removed, we can only
 * consider the parity of the number of operations that will be performed.
 *
 * If a column has an even number of stones, the stones added will always end up being even.
 *
 * If a column has an odd number of stones, the result depends on the parity of k, and also
 * on what happen to the k first piles, that will cut the "increment k" part.
 *
 * The brute force solution exceeds the time limit.
 *
 * What we can do is only keep booleans. If a pile has an odd number of stones, we will save
 * it as a 1, and if it has an even number of stones, we will save it as a 0. Then, handling
 * a 1 is flipping the previous k booleans. However, this is still O(n*k).
 *
 * We can try to compute for a 1 at index i, how many stones (or what parity) end up in the
 * first pile.
 *
 * If i = 0, nothing happens.
 *
 * Let's consider i < k. When treating pile i, all i - 1 piles get 1. Then all i - 2 get 1
 * more and end up at 2, and then 2 more and end up at 4, and then 4 more etc. So in the end
 * the first pile gets 2^(i-1) stones.
 *
 * We observed something by always handling the last pile starting with 1 stone in it and
 * all the other ones empty, and only keeping 1s and 0s. At any given move, there are always
 * exactly 4 meaningful piles, shifting from 1 each time. On the first move, the k piles are 1s,
 * On the next move, all piles are 0 except the first of the k, then it moves to the second,
 * then the third, etc, and when it's the last one, we are back to all 1s. See below for an example
 * with k = 4:
 *
 * 1 0 0 0
 *   1 1 1 1
 *     0 0 0 1
 *       0 0 1 0
 *         0 1 0 0
 *           1 0 0 0
 *             1 1 1 1
 *               0 0 0 1
 *                 0 0 1 0
 *                   0 1 0 0
 *                     1 0 0 0
 *
 * Let's summarize what we have. If k = 1, there is no chain reaction, so only the parity of piles matter.
 * For i < k, the first pile ends up odd only if i = 0 or 1.
 * For i >= k, we can know the parity of the k first piles, and since only the first and second one matter,
 * we can use this to predict the parity.
 *
 * Let's find the parity of the first and second piles depending on i and k. For a given i, i - (k + 1) * l
 * will be odd for all l. And we don't want 0 and 1 to be odd so:
 *    i - (k + 1) * l != 0 and i - (k + 1) * l != 1
 * => i != (k + 1) * l and i != (k + 1) * l + 1
 *
 * However, we also need to know how many odds are picked up to know how to flip the turn.
 * For k = 1, a 1 at index i is picked up i times before ending up in first, so i+1 times in total.
 * For k > 1, we can observe in the k=4 example that it's picked up twice each (k+1) steps. So if
 * i = (k + 1) * l + j, we can consider only j, and see that j = 1 is the only scenario where it ends
 * up picked only once. This works with k = 1.
 *
 * So we need to pair up the number of odds picked up with what number we'll end up with. We just have to
 * say that we pick up one more.
 *
 * Verdict: Accepted
 */

#include <iostream>

int main() {
  int t = 0;

  std::cin >> t;

  for (int test_case = 0; test_case < t; ++test_case) {
    // Brute force solution
    size_t n = 0;
    size_t k = 0;

    std::cin >> n >> k;

    bool alice_turn = true;

    for (size_t i = 0; i < n; ++i) {
      int pile = 0;
      std::cin >> pile;

      if (pile % 2 == 1) {
        if ((i + 1) % (k + 1) == 1) {
          alice_turn = !alice_turn;
        }
      }
    }

    // The one who cannot play loses, so if it's Alice's turn, Bob won, and vice versa
    std::cout << (alice_turn ? "Bob" : "Alice") << "\n";
  }
  return 0;
}
