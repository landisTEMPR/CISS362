#ifndef STL_UTIL_H
#define STL_UTIL_H

#include <iostream>
#include <vector>
#include <string>
#include <list>
#include <deque>
#include <set>
#include <unordered_set>
#include <unordered_map>
#include <algorithm>
#include "todo.h"

//=============================================================================
// STL_util.h
//
// * std::to_string extended to char, std::string, const char *, pair, vector,
//   list, deque, set, unordered_set, unordered_map (recursively).
//   Format:  pair (a, b)   vector/list/deque [a, b]   sets {a, b}   map {k:v}
// * std::hash extended to the same STL classes (hashes std::to_string(x)).
// * operator<< for the same STL classes (prints std::to_string(x)).
// * Set operations: is_member, has, is_subset, |, &, -, crossprod, powset.
//
// IMPORTANT: All prototypes are declared BEFORE any implementation so that the
// recursive calls (e.g. to_string of a vector of pairs) can find each other.
//=============================================================================

/// @file STL_util.h
/// @brief Printing, hashing and set operations for STL containers. Every
///        other header builds on these.
///
/// - std::to_string extended to char, std::string, const char *, pair,
///   vector, list, deque, set, unordered_set and unordered_map, recursively.
///   Format: pair (a, b), vector/list/deque [a, b], sets {a, b}, map {k:v}.
/// - std::hash extended to the same STL classes (hashes std::to_string(x)),
///   so sets of states and pairs of states can be keys of an unordered_map.
/// - operator<< for the same STL classes (prints std::to_string(x)).
/// - Set operations: is_member, has, is_subset, |, &, -, crossprod, powset.

//-----------------------------------------------------------------------------
// Prototypes of std::to_string extensions
//-----------------------------------------------------------------------------
namespace std
{
    /// @name std::to_string extensions
    /// Format: pair (a, b), vector/list/deque [a, b], sets {a, b}, map {k:v}.
    /// Elements are printed recursively. Unordered containers print sorted
    /// by element string, so equal containers always print the same. The
    /// overloads taking @c less sort by that comparison instead.
    ///@{
    /// @brief Formats a value as a string, recursively for containers.
    std::string to_string(char c);
    std::string to_string(const std::string & x);
    std::string to_string(const char * x);

    template < typename S, typename T >
    std::string to_string(const std::pair< S, T > & x);

    // Helper: prints the elements of any iterable container between begin/end.
    template < typename T >
    std::string container_to_string_(const T & x,
                                     const std::string & begin,
                                     const std::string & end);

    template < typename T >
    std::string to_string(const std::vector< T > & x);

    template < typename T >
    std::string to_string(const std::list< T > & x);

    template < typename T >
    std::string to_string(const std::deque< T > & x);

    template < typename T >
    std::string to_string(const std::set< T > & x);

    template < typename T, typename LESS >
    std::string to_string(const std::set< T > & x, const LESS & less);

    template < typename T >
    std::string to_string(const std::unordered_set< T > & x);

    template < typename T, typename LESS >
    std::string to_string(const std::unordered_set< T > & x,
                          const LESS & less);

    template < typename S, typename T >
    std::string to_string(const std::unordered_map< S, T > & x);

    template < typename S, typename T, typename LESS >
    std::string to_string(const std::unordered_map< S, T > & x,
                          const LESS & less);
    ///@}
}

//-----------------------------------------------------------------------------
// Prototypes of std::hash extensions
//-----------------------------------------------------------------------------
namespace std
{
    /// @brief Hashes a pair by hashing std::to_string of it. The other STL
    ///        hashes in this file work the same way, so equal containers
    ///        (even unordered ones built in a different order) hash equally.
    template < typename S, typename T >
    struct hash< std::pair< S, T > >;

    template < typename T >
    struct hash< std::vector< T > >;

    template < typename T >
    struct hash< std::list< T > >;

    template < typename T >
    struct hash< std::deque< T > >;

    template < typename T >
    struct hash< std::set< T > >;

    template < typename T >
    struct hash< std::unordered_set< T > >;

    template < typename S, typename T >
    struct hash< std::unordered_map< S, T > >;
}

//-----------------------------------------------------------------------------
// Prototypes of operator<<
//-----------------------------------------------------------------------------
/// @name operator<< for STL containers
/// Each one prints std::to_string(x).
///@{
/// @brief Prints std::to_string(x).
template < typename T0, typename T1 >
std::ostream & operator<<(std::ostream & cout, const std::pair< T0, T1 > & x);

template < typename T >
std::ostream & operator<<(std::ostream & cout, const std::vector< T > & x);

template < typename T >
std::ostream & operator<<(std::ostream & cout, const std::list< T > & x);

template < typename T >
std::ostream & operator<<(std::ostream & cout, const std::deque< T > & x);

template < typename T >
std::ostream & operator<<(std::ostream & cout, const std::set< T > & x);

template < typename T >
std::ostream & operator<<(std::ostream & cout,
                          const std::unordered_set< T > & x);

template < typename S, typename T >
std::ostream & operator<<(std::ostream & cout,
                          const std::unordered_map< S, T > & x);
///@}

//-----------------------------------------------------------------------------
// Prototypes of membership / subset
//-----------------------------------------------------------------------------
/// @brief Tests set membership. Works with any container that has find().
/// @return True iff @p e is in @p X.
template < typename S, typename T >
bool is_member(const S & e, const T & X);      // e in X

/// @brief Same as is_member(), with the arguments the other way around.
/// @return True iff @p e is in @p X.
template < typename T, typename S >
bool has(const T & X, const S & e);            // e in X

/// @brief Tests whether one set is a subset of another.
/// @return True iff every element of @p X is in @p Y.
template < typename T >
bool is_subset(const T & X, const T & Y);      // X subset of Y

//-----------------------------------------------------------------------------
// Prototypes of set union
//-----------------------------------------------------------------------------
/// @name Set union
/// X | Y returns the union. X |= Y adds the elements of Y to X.
///@{
/// @brief Set union: X | Y returns it, X |= Y adds Y to X.
template < typename T >
std::set< T > & operator|=(std::set< T > & X, const std::set< T > & Y);

template < typename T >
std::set< T > operator|(const std::set< T > & X, const std::set< T > & Y);

template < typename T >
std::unordered_set< T > & operator|=(std::unordered_set< T > & X,
                                     const std::unordered_set< T > & Y);

template < typename T >
std::unordered_set< T > operator|(const std::unordered_set< T > & X,
                                  const std::unordered_set< T > & Y);
///@}

//-----------------------------------------------------------------------------
// Prototypes of set intersection
//-----------------------------------------------------------------------------
/// @name Set intersection
/// X & Y returns the intersection. X &= Y removes from X the elements not
/// in Y.
///@{
/// @brief Set intersection: X & Y returns it, X &= Y keeps only what is in Y.
template < typename T >
std::set< T > & operator&=(std::set< T > & X, const std::set< T > & Y);

template < typename T >
std::set< T > operator&(const std::set< T > & X, const std::set< T > & Y);

template < typename T >
std::unordered_set< T > & operator&=(std::unordered_set< T > & X,
                                     const std::unordered_set< T > & Y);

template < typename T >
std::unordered_set< T > operator&(const std::unordered_set< T > & X,
                                  const std::unordered_set< T > & Y);
///@}

//-----------------------------------------------------------------------------
// Prototypes of set difference
//-----------------------------------------------------------------------------
/// @name Set difference
/// X - Y returns the elements of X not in Y. X -= Y removes them from X.
/// X -= X is safe and leaves X empty.
///@{
/// @brief Set difference: X - Y returns it, X -= Y removes Y from X.
template < typename T >
std::set< T > & operator-=(std::set< T > & X, const std::set< T > & Y);

template < typename T >
std::set< T > operator-(const std::set< T > & X, const std::set< T > & Y);

template < typename T >
std::unordered_set< T > & operator-=(std::unordered_set< T > & X,
                                     const std::unordered_set< T > & Y);

template < typename T >
std::unordered_set< T > operator-(const std::unordered_set< T > & X,
                                  const std::unordered_set< T > & Y);
///@}

//-----------------------------------------------------------------------------
// Prototypes of cross product
//-----------------------------------------------------------------------------
/// @name Cross product
/// crossprod(X, Y) returns the set of all pairs (x, y) with x in X and y in Y.
///@{
/// @brief Cross product: all pairs (x, y) with x in X and y in Y.
template < typename T0, typename T1 >
std::set< std::pair< T0, T1 > > crossprod(const std::set< T0 > & X,
                                          const std::set< T1 > & Y);

template < typename T0, typename T1 >
std::unordered_set< std::pair< T0, T1 > > crossprod(
    const std::unordered_set< T0 > & X,
    const std::unordered_set< T1 > & Y);
///@}

//-----------------------------------------------------------------------------
// Prototypes of powerset
//-----------------------------------------------------------------------------
/// @name Powerset
/// powset(X) returns the set of all 2^|X| subsets of X.
///@{
/// @brief Powerset: all 2^|X| subsets of X.
template < typename T >
std::set< std::set< T > > powset(const std::set< T > & X);

template < typename T >
std::unordered_set< std::unordered_set< T > > powset(
    const std::unordered_set< T > & X);
///@}

//=============================================================================
// Implementations
//=============================================================================

//-----------------------------------------------------------------------------
// std::to_string extensions
//-----------------------------------------------------------------------------
namespace std
{
    inline std::string to_string(char c)
    {
        return {c};
    }

    inline std::string to_string(const std::string & x)
    {
        return x;
    }

    inline std::string to_string(const char * x)
    {
        return std::string(x);
    }

    template < typename S, typename T >
    std::string to_string(const std::pair< S, T > & x)
    {
        return std::string("(") +
               to_string(x.first) + ", " + to_string(x.second) +
               ")";
    }

    template < typename T >
    std::string container_to_string_(const T & x,
                                     const std::string & begin,
                                     const std::string & end)
    {
        std::string s = begin;
        bool first = true;
        for (const auto & e : x)
        {
          if (!first) { s += ", "; }
          s += to_string(e);
          first = false;
        }
        s += end;
        return s;
    }

    template < typename T >
    std::string to_string(const std::vector< T > & x)
    {
        return container_to_string_(x, "[", "]");
    }

    template < typename T >
    std::string to_string(const std::list< T > & x)
    {
        return container_to_string_(x, "[", "]");
    }

    template < typename T >
    std::string to_string(const std::deque< T > & x)
    {
        return container_to_string_(x, "[", "]");
    }

    template < typename T >
    std::string to_string(const std::set< T > & x)
    {
        return container_to_string_(x, "{", "}");
    }

    template < typename T, typename LESS >
    std::string to_string(const std::set< T > & x, const LESS & less)
    {
        std::vector< T > v(x.begin(), x.end());
        std::sort(v.begin(), v.end(), less);
        return container_to_string_(v, "{", "}");
    }

    template < typename T >
    std::string to_string(const std::unordered_set< T > & x)
    {
        // The iteration order of an unordered_set is not fixed, so two EQUAL
        // sets can iterate differently. Sorting the element strings makes
        // equal sets always print the same, which the hashes below rely on
        // (including hashes of pairs/vectors that contain unordered_sets).
        std::vector< std::string > v;
        for (const auto & e : x) v.push_back(to_string(e));
        std::sort(v.begin(), v.end());
        return container_to_string_(v, "{", "}");
    }

    template < typename T, typename LESS >
    std::string to_string(const std::unordered_set< T > & x,
                          const LESS & less)
    {
        std::vector< T > v(x.begin(), x.end());
        std::sort(v.begin(), v.end(), less);
        return container_to_string_(v, "{", "}");
    }

    template < typename S, typename T >
    std::string to_string(const std::unordered_map< S, T > & x)
    {
        // "{k0:v0, k1:v1, ...}", sorted by string for the same reason as
        // unordered_set.
        std::vector< std::string > v;
        for (const auto & kv : x)
            v.push_back(to_string(kv.first) + ":" + to_string(kv.second));
        std::sort(v.begin(), v.end());
        return container_to_string_(v, "{", "}");
    }

    template < typename S, typename T, typename LESS >
    std::string to_string(const std::unordered_map< S, T > & x,
                          const LESS & less)
    {
        std::vector< std::pair< S, T > > v(x.begin(), x.end());
        std::sort(v.begin(), v.end(),
                  [&](const std::pair< S, T > & a, const std::pair< S, T > & b)
                  { return less(a.first, b.first); });
        std::vector< std::string > s;
        for (const auto & kv : v)
            s.push_back(to_string(kv.first) + ":" + to_string(kv.second));
        return container_to_string_(s, "{", "}");
    }
}

//-----------------------------------------------------------------------------
// std::hash extensions (hash the std::to_string value, as in the handout)
//-----------------------------------------------------------------------------
namespace std
{
    template < typename S, typename T >
    struct hash< std::pair< S, T > >
    {
        size_t operator()(const std::pair< S, T > & x) const
        {
            return std::hash< std::string >{}(std::to_string(x));
        }
    };

    template < typename T >
    struct hash< std::vector< T > >
    {
        size_t operator()(const std::vector< T > & x) const
        {
            return std::hash< std::string >{}(std::to_string(x));
        }
    };

    template < typename T >
    struct hash< std::list< T > >
    {
        size_t operator()(const std::list< T > & x) const
        {
            return std::hash< std::string >{}(std::to_string(x));
        }
    };

    template < typename T >
    struct hash< std::deque< T > >
    {
        size_t operator()(const std::deque< T > & x) const
        {
            return std::hash< std::string >{}(std::to_string(x));
        }
    };

    template < typename T >
    struct hash< std::set< T > >
    {
        size_t operator()(const std::set< T > & x) const
        {
            return std::hash< std::string >{}(std::to_string(x));
        }
    };

    template < typename T >
    struct hash< std::unordered_set< T > >
    {
        size_t operator()(const std::unordered_set< T > & x) const
        {
            // Equal sets MUST get equal hashes. This is safe because
            // to_string(unordered_set) sorts the elements, so equal sets
            // always produce the same string.
            return std::hash< std::string >{}(std::to_string(x));
        }
    };

    template < typename S, typename T >
    struct hash< std::unordered_map< S, T > >
    {
        size_t operator()(const std::unordered_map< S, T > & x) const
        {
            // Order-independent for the same reason as unordered_set.
            return std::hash< std::string >{}(std::to_string(x));
        }
    };
}

//-----------------------------------------------------------------------------
// operator<<
//-----------------------------------------------------------------------------
template < typename T0, typename T1 >
std::ostream & operator<<(std::ostream & cout, const std::pair< T0, T1 > & x)
{
    return cout << std::to_string(x);
}

template < typename T >
std::ostream & operator<<(std::ostream & cout, const std::vector< T > & x)
{
    return cout << std::to_string(x);
}

template < typename T >
std::ostream & operator<<(std::ostream & cout, const std::list< T > & x)
{
    return cout << std::to_string(x);
}

template < typename T >
std::ostream & operator<<(std::ostream & cout, const std::deque< T > & x)
{
    return cout << std::to_string(x);
}

template < typename T >
std::ostream & operator<<(std::ostream & cout, const std::set< T > & x)
{
    return cout << std::to_string(x);
}

template < typename T >
std::ostream & operator<<(std::ostream & cout,
                          const std::unordered_set< T > & x)
{
    return cout << std::to_string(x);
}

template < typename S, typename T >
std::ostream & operator<<(std::ostream & cout,
                          const std::unordered_map< S, T > & x)
{
    return cout << std::to_string(x);
}

//-----------------------------------------------------------------------------
// Membership / subset
//-----------------------------------------------------------------------------
template < typename S, typename T >
bool is_member(const S & e, const T & X)
{
    return X.find(e) != X.end();
}

template < typename T, typename S >
bool has(const T & X, const S & e)
{
    return is_member(e, X);
}

template < typename T >
bool is_subset(const T & X, const T & Y)
{
    for (const auto & e : X)
        if (!is_member(e, Y)) return false;
    return true;
}

//-----------------------------------------------------------------------------
// Set union
//-----------------------------------------------------------------------------
template < typename T >
std::set< T > & operator|=(std::set< T > & X, const std::set< T > & Y)
{
    if (&X != &Y) X.insert(Y.begin(), Y.end());
    return X;
}

template < typename T >
std::set< T > operator|(const std::set< T > & X, const std::set< T > & Y)
{
    std::set< T > Z(X);
    return Z |= Y;
}

template < typename T >
std::unordered_set< T > & operator|=(std::unordered_set< T > & X,
                                     const std::unordered_set< T > & Y)
{
    if (&X != &Y) X.insert(Y.begin(), Y.end());
    return X;
}

template < typename T >
std::unordered_set< T > operator|(const std::unordered_set< T > & X,
                                  const std::unordered_set< T > & Y)
{
    std::unordered_set< T > Z(X);
    return Z |= Y;
}

//-----------------------------------------------------------------------------
// Set intersection
//-----------------------------------------------------------------------------
template < typename T >
std::set< T > & operator&=(std::set< T > & X, const std::set< T > & Y)
{
    for (auto p = X.begin(); p != X.end(); )
    {
        if (is_member(*p, Y)) ++p;
        else p = X.erase(p);
    }
    return X;
}

template < typename T >
std::set< T > operator&(const std::set< T > & X, const std::set< T > & Y)
{
    std::set< T > Z(X);
    return Z &= Y;
}

template < typename T >
std::unordered_set< T > & operator&=(std::unordered_set< T > & X,
                                     const std::unordered_set< T > & Y)
{
    for (auto p = X.begin(); p != X.end(); )
    {
        if (is_member(*p, Y)) ++p;
        else p = X.erase(p);
    }
    return X;
}

template < typename T >
std::unordered_set< T > operator&(const std::unordered_set< T > & X,
                                  const std::unordered_set< T > & Y)
{
    std::unordered_set< T > Z(X);
    return Z &= Y;
}

//-----------------------------------------------------------------------------
// Set difference
//-----------------------------------------------------------------------------
template < typename T >
std::set< T > & operator-=(std::set< T > & X, const std::set< T > & Y)
{
    if (&X == &Y) { X.clear(); return X; }   // X - X; can't erase while iterating
    for (const auto & e : Y) X.erase(e);
    return X;
}

template < typename T >
std::set< T > operator-(const std::set< T > & X, const std::set< T > & Y)
{
    std::set< T > Z(X);
    return Z -= Y;
}

template < typename T >
std::unordered_set< T > & operator-=(std::unordered_set< T > & X,
                                     const std::unordered_set< T > & Y)
{
    if (&X == &Y) { X.clear(); return X; }   // X - X; can't erase while iterating
    for (const auto & e : Y) X.erase(e);
    return X;
}

template < typename T >
std::unordered_set< T > operator-(const std::unordered_set< T > & X,
                                  const std::unordered_set< T > & Y)
{
    std::unordered_set< T > Z(X);
    return Z -= Y;
}

//-----------------------------------------------------------------------------
// Cross product
//-----------------------------------------------------------------------------
template < typename T0, typename T1 >
std::set< std::pair< T0, T1 > > crossprod(const std::set< T0 > & X,
                                          const std::set< T1 > & Y)
{
    std::set< std::pair< T0, T1 > > Z;
    for (const auto & x : X)
        for (const auto & y : Y)
            Z.insert({x, y});
    return Z;
}

template < typename T0, typename T1 >
std::unordered_set< std::pair< T0, T1 > > crossprod(
    const std::unordered_set< T0 > & X,
    const std::unordered_set< T1 > & Y)
{
    std::unordered_set< std::pair< T0, T1 > > Z;
    for (const auto & x : X)
        for (const auto & y : Y)
            Z.insert({x, y});
    return Z;
}

//-----------------------------------------------------------------------------
// Powerset
//   Start with { {} }. For each x in X, add a copy of every subset so far
//   with x added to it.
//-----------------------------------------------------------------------------
template < typename T >
std::set< std::set< T > > powset(const std::set< T > & X)
{
    std::set< std::set< T > > P;
    P.insert(std::set< T >());
    for (const auto & x : X)
    {
        auto old = P;
        for (auto s : old)
        {
            s.insert(x);
            P.insert(s);
        }
    }
    return P;
}

template < typename T >
std::unordered_set< std::unordered_set< T > > powset(
    const std::unordered_set< T > & X)
{
    std::unordered_set< std::unordered_set< T > > P;
    P.insert(std::unordered_set< T >());
    for (const auto & x : X)
    {
        auto old = P;
        for (auto s : old)
        {
            s.insert(x);
            P.insert(s);
        }
    }
    return P;
}

#endif
