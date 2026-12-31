// Problem: Weird Algorithm
// Link: https://cses.fi/problemset/task/1068
// Topic: Introductory Problems

#include <iostream>
#include <vector>

using namespace std;

vector<long long> weirdAlgorithm(long long n) {
  vector<long long> sequence;
  sequence.push_back(n);

  while (n != 1) {
    if (n % 2 == 0) {
      n /= 2;
    } else {
      n = n * 3 + 1;
    }
    sequence.push_back(n);
  }
  return sequence;
}

int main() {
  long long n;
  cin >> n;

  vector<long long> result = weirdAlgorithm(n);

  for (long long num : result) {
    cout << num << " ";
  }
  cout << endl;

  return 0;
}
