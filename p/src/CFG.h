#ifndef CFG_H
#define CFG_H

#include <vector>
#include <stdexcept>
#include <unordered_set>
#include "STL_util.h"

/// @file CFG.h
/// @brief Context-free grammars: the CFG class, the Chomsky Normal Form
///        check, and the CYK membership algorithm.

//=============================================================================
/// @brief A context-free grammar G = (V, T, R, start).
///
/// Variables and terminals use the same type and are told apart by the sets
/// V and T (which must be disjoint). A rule A -> X1 X2 ... Xn is a pair
/// (A, [X1, X2, ..., Xn]). An epsilon rule A -> epsilon is (A, []).
///
/// Example (S -> aSb | epsilon):
/// @code
/// CFG< std::string > G({"S"}, {"a", "b"},
///                      {{"S", {"a", "S", "b"}}, {"S", {}}},
///                      "S");
/// @endcode
///
/// @tparam X Type of the grammar symbols.
//=============================================================================
template < typename X >
class CFG
{
public:
    typedef std::unordered_set< X >          Symbols_t;  ///< A set of symbols.
    typedef std::pair< X, std::vector< X > > Rule_t;     ///< A rule (A, right side).
    typedef std::vector< Rule_t >            Rules_t;    ///< A list of rules.

    /// @brief Builds a grammar and checks that it is valid.
    /// @param V The variables.
    /// @param T The terminals. Must be disjoint from @p V.
    /// @param R The rules.
    /// @param start The start variable.
    /// @throws std::invalid_argument if V and T overlap, start is not in V,
    ///         a rule's left side is not in V, or a right-side symbol is not
    ///         in V or T.
    CFG(const Symbols_t & V, const Symbols_t & T, const Rules_t & R,
        const X & start)
        : V_(V), T_(T), R_(R), start_(start)
    {
        validate();
    }

    // True iff every rule is A -> BC (B, C variables) or A -> a (a terminal).
    // (Optionally also allow start -> epsilon.)
    // start -> epsilon is allowed only if start never appears on a right side.
    /// @brief Checks whether the grammar is in Chomsky Normal Form.
    /// @return True iff every rule is A -> BC (B, C variables) or A -> a
    ///         (a terminal), except that start -> epsilon is also allowed
    ///         when start never appears on a right side.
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

    const Symbols_t & V()     const { return V_; }      ///< The variables.
    const Symbols_t & T()     const { return T_; }      ///< The terminals.
    const Rules_t   & R()     const { return R_; }      ///< The rules.
    const X         & start() const { return start_; }  ///< The start variable.

    /// @brief Formats the grammar as "CFG(V=..., T=..., R=..., start=...)".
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

/// @brief Prints G.to_string().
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

/// @brief Decides whether a grammar generates a word (CYK algorithm).
///
/// Dynamic programming over substrings: table[i][j] is the set of variables
/// that generate w[i..j]. Runs in O(n^3 |R|) time for a word of length n.
///
/// @param G The grammar. Must be in Chomsky Normal Form.
/// @param w The word, as a list of terminals.
/// @return True iff @p G generates @p w.
/// @throws std::invalid_argument if @p G is not in Chomsky Normal Form.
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
