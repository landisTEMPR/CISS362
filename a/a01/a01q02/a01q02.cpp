//=========================
//
//  Name : Brysen Landis
//
//  File : a01q02.cpp
//
//=========================

#include <iostream>
#include <vector>
#include <algorithm>


std::ostream & operator<<(std::ostream & cout, const std::vector<int>& v)
{
  for (unsigned int i = 0; i < v.size(); i++)
  {
    cout << v[i];
  }
  return cout;
}


// Sorted list of all pairwise differences X[j] - X[i] (i < j).
std::vector<int> Delta(std::vector<int> X)
{
  std::vector<int> L;
  for (size_t i = 0; i < X.size(); i++)
  {
    for (size_t j = i + 1; j < X.size(); j++)
    {
      L.push_back(X[j] - X[i]);
    }
  }
  std::sort(L.begin(), L.end());
  return L;
}


// Try every ascending X = {0, x_1, ..., x_{k-2}, M} with values in 0..M.
// Values are chosen in increasing order, so solutions come out in
// dictionary order.
void search(std::vector<int>& X, int next, int M, size_t k,
            const std::vector<int>& L)
{
  if (X.size() == k - 1)
  {
    X.push_back(M);
    if (Delta(X) == L)
    {
      std::cout << X << '\n';
    }
    X.pop_back();
    return;
  }
  for (int v = next; v < M; v++)
  {
    X.push_back(v);
    search(X, v + 1, M, k, L);
    X.pop_back();
  }
}


void SOLVE(std::vector<int> L)
{
  std::sort(L.begin(), L.end());

  // |L| = k(k-1)/2 where k = |X|
  size_t k = 0;
  while (k * (k - 1) / 2 < L.size())
  {
    k++;
  }
  if (L.empty() || k * (k - 1) / 2 != L.size())
  {
    return;
  }

  // The largest difference is max(X) - 0, so X contains 0 and M.
  int M = L.back();
  std::vector<int> X;
  X.push_back(0);
  search(X, 1, M, k, L);
}


int main()
{
  std::vector<int> L;
  int n;
  while (std::cin >> n && n != -1)
  {
    L.push_back(n);
  }

  SOLVE(L);

  return 0;
}
