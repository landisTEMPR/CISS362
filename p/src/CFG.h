#ifndef CFG_H
#define CFG_H

#include <vector>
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
    bool is_CNF() const
    {
        TODO("CFG::is_CNF");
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
        // TODO: CFG::validate (left empty so the skeleton can run)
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
    TODO("cyk");
}

// (Optional) shift-reduce parser goes here.

#endif
