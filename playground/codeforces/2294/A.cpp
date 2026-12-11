/**
 * https://codeforces.com/problemset/problem/2294/A
 *
 * We are given a string $s$ of length $n$ consisting of lowercase English letters. We
 * can perform the following operation on the string $s$ any number of times: choose an
 * index $i$ where the $i$-th character of $s$ is different from the $(i + 1)$-th character
 * of $s$ and remove the $i+1$-th character from $s$.
 *
 * We want to determine the minimum possible length of the string $s$ at the end of the process.
 *
 * We can see that if, for instance, a $a$ is followed by any number of $b$'s, we can remove
 * all the $b$'s. Also, if a string has only one type of character, we cannot remove any
 * characters. If a string begins with $n$ time the same character, we cannot remove
 * any of those first $n$ characters.
 *
 * By proceeding through the characters in reverse order, each time we see a change in character,
 * we can remove all of the following characters. This way, we can remove all characters except
 * for the first $n$ identical characters. Thus, the minimum possible length of the string $s$
 * is equal to the number of identical characters at the beginning of the string $s$.
 *
 * Verdict: Accepted
 */

#include <iostream>
#include <string>

int main() {
  int t = 0;

  std::cin >> t;

  for (int test_case = 0; test_case < t; ++test_case) {
    int n = 0;
    std::string s;

    std::cin >> n;
    std::cin >> s;

    int counter = 0;
    char initial_char = 0;

    for (char c : s) {
      if (initial_char == 0) {
        initial_char = c;
      }

      if (c == initial_char) {
        ++counter;
      } else {
        break;
      }
    }

    std::cout << counter << "\n";
  }

  return 0;
}
