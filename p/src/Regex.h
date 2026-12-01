#ifndef REGEX_H
#define REGEX_H

#include <memory>
#include <vector>
#include "STL_util.h"
#include "NFA.h"

//=============================================================================
// Regex< S >
//   A regular expression over symbols of type S, stored as a syntax tree.
//
// Build one with the static constructors and operators:
//   typedef Regex< char > R;
//   R r = (R::symbol('a') | R::symbol('b')).star() + R::symbol('c');
//                                                    // (a+b)*c
//   r(w)  -> true iff w is in L(r)
//
//   |      union
//   +      concatenation
//   star() Kleene star
//=============================================================================
template < typename S >
class Regex
{
public:
    enum class Kind { EMPTY_SET, EPSILON, SYMBOL, UNION, CONCAT, STAR };

    static Regex empty_set()        { return Regex(Kind::EMPTY_SET); }
    static Regex epsilon()          { return Regex(Kind::EPSILON); }
    static Regex symbol(const S & a)
    {
        Regex r(Kind::SYMBOL);
        r.node_->sym = a;
        return r;
    }

    Regex operator|(const Regex & rhs) const { return Regex(Kind::UNION, *this, rhs); }
    Regex operator+(const Regex & rhs) const { return Regex(Kind::CONCAT, *this, rhs); }
    Regex star() const                       { return Regex(Kind::STAR, *this); }

    Kind kind() const          { return node_->kind; }
    const S & sym() const      { return node_->sym; }          // SYMBOL only
    Regex left() const         { return Regex(node_->left); }  // UNION/CONCAT/STAR
    Regex right() const        { return Regex(node_->right); } // UNION/CONCAT

    // Returns true iff w is in the language of this regex.
    // Suggestion: convert to an NFA with to_NFA(*this, ...) and run it, or
    // use Brzozowski derivatives.
    bool operator()(const std::vector< S > & w) const
    {
        TODO("Regex::operator()");
    }

    // Fully parenthesized, e.g. "((a+b)*c)". Uses "+" for union.
    std::string to_string() const
    {
        TODO("Regex::to_string");
    }

private:
    struct Node
    {
        Kind kind;
        S sym{};
        std::shared_ptr< Node > left, right;
    };

    explicit Regex(Kind k)
        : node_(std::make_shared< Node >())
    {
        node_->kind = k;
    }

    Regex(Kind k, const Regex & l)
        : Regex(k)
    {
        node_->left = l.node_;
    }

    Regex(Kind k, const Regex & l, const Regex & r)
        : Regex(k)
    {
        node_->left = l.node_;
        node_->right = r.node_;
    }

    explicit Regex(std::shared_ptr< Node > n)
        : node_(n)
    {}

    std::shared_ptr< Node > node_;
};

template < typename S >
std::ostream & operator<<(std::ostream & cout, const Regex< S > & r)
{
    return cout << r.to_string();
}

//-----------------------------------------------------------------------------
// Conversions
//-----------------------------------------------------------------------------

// Regex -> NFA (Thompson's construction). States are ints from a counter.
// epsilon is the S value the NFA uses for epsilon; Sigma is the alphabet.
template < typename S >
NFA< S, int > to_NFA(const Regex< S > & r,
                     const std::unordered_set< S > & Sigma,
                     const S & epsilon)
{
    TODO("to_NFA(Regex)");
}

// NFA -> Regex (state elimination using a generalized NFA whose edges are
// labeled by regexes).
template < typename S, typename Q >
Regex< S > to_regex(const NFA< S, Q > & N)
{
    TODO("to_regex(NFA)");
}

#endif
