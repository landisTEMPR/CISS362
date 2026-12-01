#ifndef REGEX_H
#define REGEX_H

#include <functional>
#include <map>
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

    // Simplifying versions of |, + and star(). They drop obvious empty-set
    // and epsilon terms so that derivatives and state elimination don't
    // build huge regexes.
    static Regex union_of(const Regex & r, const Regex & s)
    {
        if (r.kind() == Kind::EMPTY_SET) return s;
        if (s.kind() == Kind::EMPTY_SET) return r;
        if (r.node_ == s.node_) return r;
        return r | s;
    }

    static Regex concat_of(const Regex & r, const Regex & s)
    {
        if (r.kind() == Kind::EMPTY_SET || s.kind() == Kind::EMPTY_SET)
            return empty_set();
        if (r.kind() == Kind::EPSILON) return s;
        if (s.kind() == Kind::EPSILON) return r;
        return r + s;
    }

    static Regex star_of(const Regex & r)
    {
        if (r.kind() == Kind::EMPTY_SET || r.kind() == Kind::EPSILON)
            return epsilon();
        if (r.kind() == Kind::STAR) return r;
        return r.star();
    }

    // True iff the empty word is in the language of this regex.
    bool nullable() const
    {
        switch (kind())
        {
            case Kind::EMPTY_SET: return false;
            case Kind::EPSILON:   return true;
            case Kind::SYMBOL:    return false;
            case Kind::UNION:     return left().nullable() || right().nullable();
            case Kind::CONCAT:    return left().nullable() && right().nullable();
            case Kind::STAR:      return true;
        }
        return false;
    }

    // Brzozowski derivative: L(r.derivative(a)) = { w : aw in L(r) }.
    Regex derivative(const S & a) const
    {
        switch (kind())
        {
            case Kind::EMPTY_SET:
            case Kind::EPSILON:
                return empty_set();
            case Kind::SYMBOL:
                return sym() == a ? epsilon() : empty_set();
            case Kind::UNION:
                return union_of(left().derivative(a), right().derivative(a));
            case Kind::CONCAT:
            {
                // d(rs) = d(r)s, plus d(s) if r can be empty
                Regex d = concat_of(left().derivative(a), right());
                return left().nullable()
                     ? union_of(d, right().derivative(a))
                     : d;
            }
            case Kind::STAR:
                // d(r*) = d(r)r*
                return concat_of(left().derivative(a), *this);
        }
        return empty_set();
    }

    // Returns true iff w is in the language of this regex.
    // Uses Brzozowski derivatives: w = a1...an is in L(r) iff the derivative
    // of r by a1, then a2, ..., then an is nullable.
    bool operator()(const std::vector< S > & w) const
    {
        Regex r = *this;
        for (const auto & a : w)
        {
            r = r.derivative(a);
            if (r.kind() == Kind::EMPTY_SET) return false;
        }
        return r.nullable();
    }

    // Fully parenthesized, e.g. "((a+b)*c)". Uses "+" for union.
    std::string to_string() const
    {
        switch (kind())
        {
            case Kind::EMPTY_SET: return "∅";
            case Kind::EPSILON:   return "ε";
            case Kind::SYMBOL:    return std::to_string(sym());
            case Kind::UNION:
                return "(" + left().to_string() + "+" + right().to_string() + ")";
            case Kind::CONCAT:
                return "(" + left().to_string() + right().to_string() + ")";
            case Kind::STAR:
                return left().to_string() + "*";
        }
        return "";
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
    typedef typename Regex< S >::Kind K;
    typename NFA< S, int >::Delta_t delta;
    int n = 0;

    // Builds the fragment for r. Every fragment has one start state and one
    // final state, returned as (start, final).
    std::function< std::pair< int, int >(const Regex< S > &) > build =
        [&](const Regex< S > & r) -> std::pair< int, int >
    {
        int s = n++, f = n++;
        switch (r.kind())
        {
            case K::EMPTY_SET:
                break;
            case K::EPSILON:
                delta[{s, epsilon}].insert(f);
                break;
            case K::SYMBOL:
                delta[{s, r.sym()}].insert(f);
                break;
            case K::UNION:
            {
                auto a = build(r.left()), b = build(r.right());
                delta[{s, epsilon}].insert(a.first);
                delta[{s, epsilon}].insert(b.first);
                delta[{a.second, epsilon}].insert(f);
                delta[{b.second, epsilon}].insert(f);
                break;
            }
            case K::CONCAT:
            {
                auto a = build(r.left()), b = build(r.right());
                delta[{s, epsilon}].insert(a.first);
                delta[{a.second, epsilon}].insert(b.first);
                delta[{b.second, epsilon}].insert(f);
                break;
            }
            case K::STAR:
            {
                auto a = build(r.left());
                delta[{s, epsilon}].insert(a.first);
                delta[{s, epsilon}].insert(f);
                delta[{a.second, epsilon}].insert(a.first);
                delta[{a.second, epsilon}].insert(f);
                break;
            }
        }
        return {s, f};
    };

    auto sf = build(r);
    std::unordered_set< int > states;
    for (int i = 0; i < n; ++i) states.insert(i);
    return NFA< S, int >(Sigma, states, sf.first, {sf.second}, delta, epsilon);
}

// NFA -> Regex (state elimination using a generalized NFA whose edges are
// labeled by regexes).
template < typename S, typename Q >
Regex< S > to_regex(const NFA< S, Q > & N)
{
    typedef Regex< S > R;

    // Number N's states 0..n-1, and add a new start n and a new final n+1.
    std::unordered_map< Q, int > id;
    for (const auto & q : N.Q_set()) id.insert({q, (int) id.size()});
    const int n = (int) id.size(), start = n, final_ = n + 1;

    // edge[(i, j)] = regex on the edge i -> j. A missing edge means empty set.
    std::map< std::pair< int, int >, R > edge;
    auto add = [&](int i, int j, const R & r)
    {
        auto p = edge.find({i, j});
        if (p == edge.end()) edge.emplace(std::make_pair(i, j), r);
        else p->second = R::union_of(p->second, r);
    };

    add(start, id.at(N.q0()), R::epsilon());
    for (const auto & f : N.F()) add(id.at(f), final_, R::epsilon());
    for (const auto & kv : N.delta())
    {
        const S & a = kv.first.second;
        R label = a == N.epsilon() ? R::epsilon() : R::symbol(a);
        for (const auto & p : kv.second)
            add(id.at(kv.first.first), id.at(p), label);
    }

    // Eliminate states 0..n-1 one at a time. For every path i -> k -> j,
    // add the edge i -> j labeled  R(i,k) R(k,k)* R(k,j).
    for (int k = 0; k < n; ++k)
    {
        auto loop = edge.find({k, k});
        R mid = loop == edge.end() ? R::epsilon() : R::star_of(loop->second);

        std::vector< std::pair< int, R > > in, out;
        for (const auto & e : edge)
        {
            int i = e.first.first, j = e.first.second;
            if (j == k && i != k) in.push_back({i, e.second});
            if (i == k && j != k) out.push_back({j, e.second});
        }
        for (const auto & x : in)
            for (const auto & y : out)
                add(x.first, y.first,
                    R::concat_of(R::concat_of(x.second, mid), y.second));

        for (auto p = edge.begin(); p != edge.end(); )
        {
            if (p->first.first == k || p->first.second == k) p = edge.erase(p);
            else ++p;
        }
    }

    auto p = edge.find({start, final_});
    return p == edge.end() ? R::empty_set() : p->second;
}

#endif
