#ifndef CFG_H
#define CFG_H

#include <vector>
#include <stdexcept>
#include <unordered_set>
#include "STL_util.h"

//=============================================================================
// CFG< X >
//   X = type of the grammar symbols. Variables and terminals use the same type
//   and are told apart by the sets V and T (which must be disjoint).
//
//   A rule A -> X1 X2 ... Xn is a pair (A, [X1, X2, ..., Xn]).
//   An epsilon rule A -> epsilon is (A, []).
//
// Example (S -> aSb | epsilon):
//   CFG< std::string > G({"S"}, {"a", "b"},
//                        {{"S", {"a", "S", "b"}}, {"S", {}}},
//                        "S");
//=============================================================================
template < typename X >
class CFG
{
public:
    typedef std::unordered_set< X >          Symbols_t;
    typedef std::pair< X, std::vector< X > > Rule_t;
    typedef std::vector< Rule_t >            Rules_t;

    CFG(const Symbols_t & V, const Symbols_t & T, const Rules_t & R,
        const X & start)
        : V_(V), T_(T), R_(R), start_(start)
    {
        validate();
    }

    // True iff every rule is A -> BC (B, C variables) or A -> a (a terminal).
    // (Optionally also allow start -> epsilon.)
    // start -> epsilon is allowed only if start never appears on a right side.
    bool is_CNF() const
    {
        bool start_on_right = false;
        for (const auto & r : R_)
            for (const auto & x : r.second)
                if (x == start_) start_on_right = true;

        for (const auto & r : R_)
        {
            const auto & rhs = r.second;
            if (rhs.size() == 2 && is_member(rhs[0], V_) && is_member(rhs[1], V_))
                continue;
            if (rhs.size() == 1 && is_member(rhs[0], T_))
                continue;
            if (rhs.empty() && r.first == start_ && !start_on_right)
                continue;
            return false;
        }
        return true;
    }

    const Symbols_t & V()     const { return V_; }
    const Symbols_t & T()     const { return T_; }
    const Rules_t   & R()     const { return R_; }
    const X         & start() const { return start_; }

    std::string to_string() const
    {
        return "CFG(V=" + std::to_string(V_) +
               ", T=" + std::to_string(T_) +
               ", R=" + std::to_string(R_) +
               ", start=" + std::to_string(start_) + ")";
    }

private:
    // Should throw std::invalid_argument if V and T overlap, start not in V,
    // a rule's left side is not in V, or a right-side symbol is not in V or T.
    void validate() const
    {
        if (!(V_ & T_).empty())
            throw std::invalid_argument("CFG: V and T overlap");
        if (!is_member(start_, V_))
            throw std::invalid_argument("CFG: start is not in V");
        for (const auto & r : R_)
        {
            if (!is_member(r.first, V_))
                throw std::invalid_argument(
                    "CFG: left side " + std::to_string(r.first) + " is not in V");
            for (const auto & x : r.second)
                if (!is_member(x, V_) && !is_member(x, T_))
                    throw std::invalid_argument(
                        "CFG: symbol " + std::to_string(x) +
                        " is not in V or T");
        }
    }

    Symbols_t V_;
    Symbols_t T_;
    Rules_t   R_;
    X         start_;
};

template < typename X >
std::ostream & operator<<(std::ostream & cout, const CFG< X > & G)
{
    return cout << G.to_string();
}

//-----------------------------------------------------------------------------
// Cocke-Younger-Kasami
//   G must be in Chomsky Normal Form. Returns true iff G generates w.
//   table[i][j] = set of variables that generate w[i..j].
//-----------------------------------------------------------------------------
template < typename X >
bool cyk(const CFG< X > & G, const std::vector< X > & w)
{
    if (!G.is_CNF())
        throw std::invalid_argument("cyk: G is not in Chomsky Normal Form");

    const size_t n = w.size();
    if (n == 0)
    {
        // Only start -> epsilon can generate the empty word in CNF.
        for (const auto & r : G.R())
            if (r.first == G.start() && r.second.empty()) return true;
        return false;
    }

    std::vector< std::vector< std::unordered_set< X > > >
        table(n, std::vector< std::unordered_set< X > >(n));

    // Substrings of length 1: A -> w[i]
    for (size_t i = 0; i < n; ++i)
        for (const auto & r : G.R())
            if (r.second.size() == 1 && r.second[0] == w[i])
                table[i][i].insert(r.first);

    // Longer substrings w[i..j]: A -> BC where B generates w[i..k] and C
    // generates w[k+1..j].
    for (size_t len = 2; len <= n; ++len)
        for (size_t i = 0; i + len <= n; ++i)
        {
            size_t j = i + len - 1;
            for (size_t k = i; k < j; ++k)
                for (const auto & r : G.R())
                    if (r.second.size() == 2 &&
                        is_member(r.second[0], table[i][k]) &&
                        is_member(r.second[1], table[k + 1][j]))
                        table[i][j].insert(r.first);
        }

    return is_member(G.start(), table[0][n - 1]);
}

// (Optional) shift-reduce parser goes here.

#endif
