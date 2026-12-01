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

//-----------------------------------------------------------------------------
// Prototypes of std::to_string extensions
//-----------------------------------------------------------------------------
namespace std
{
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
}

//-----------------------------------------------------------------------------
// Prototypes of std::hash extensions
//-----------------------------------------------------------------------------
namespace std
{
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

//-----------------------------------------------------------------------------
// Prototypes of membership / subset
//-----------------------------------------------------------------------------
template < typename S, typename T >
bool is_member(const S & e, const T & X);      // e in X

template < typename T, typename S >
bool has(const T & X, const S & e);            // e in X

template < typename T >
bool is_subset(const T & X, const T & Y);      // X subset of Y

//-----------------------------------------------------------------------------
// Prototypes of set union
//-----------------------------------------------------------------------------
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

//-----------------------------------------------------------------------------
// Prototypes of set intersection
//-----------------------------------------------------------------------------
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

//-----------------------------------------------------------------------------
// Prototypes of set difference
//-----------------------------------------------------------------------------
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

//-----------------------------------------------------------------------------
// Prototypes of cross product
//-----------------------------------------------------------------------------
template < typename T0, typename T1 >
std::set< std::pair< T0, T1 > > crossprod(const std::set< T0 > & X,
                                          const std::set< T1 > & Y);

template < typename T0, typename T1 >
std::unordered_set< std::pair< T0, T1 > > crossprod(
    const std::unordered_set< T0 > & X,
    const std::unordered_set< T1 > & Y);

//-----------------------------------------------------------------------------
// Prototypes of powerset
//-----------------------------------------------------------------------------
template < typename T >
std::set< std::set< T > > powset(const std::set< T > & X);

template < typename T >
std::unordered_set< std::unordered_set< T > > powset(
    const std::unordered_set< T > & X);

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
        // TODO (optional): copy into a vector, std::sort with less, print.
        (void) less;
        return to_string(x);
    }

    template < typename T >
    std::string to_string(const std::unordered_set< T > & x)
    {
        // NOTE: iteration order of an unordered_set is not fixed, so two
        // EQUAL sets can print differently. That matters for hashing -- see
        // hash< std::unordered_set< T > > below.
        
        
        return container_to_string_(x, "{", "}");
    }

    template < typename T, typename LESS >
    std::string to_string(const std::unordered_set< T > & x,
                          const LESS & less)
    {
        // TODO (optional): copy into a vector, std::sort with less, print.
        (void) less;
        return to_string(x);
    }

    template < typename S, typename T >
    std::string to_string(const std::unordered_map< S, T > & x)
    {
        // TODO: return "{k0:v0, k1:v1, ...}"
        TODO("to_string(unordered_map)");
    }

    template < typename S, typename T, typename LESS >
    std::string to_string(const std::unordered_map< S, T > & x,
                          const LESS & less)
    {
        // TODO (optional): same as above with keys ordered by less.
        (void) less;
        return to_string(x);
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
            // TODO: equal sets MUST get equal hashes. Two equal unordered_sets
            // may iterate in different orders, so hashing to_string(x)
            // directly is WRONG. Make it order-independent, e.g.
            //   - sort the element strings before joining them, or
            //   - sum the hashes of the elements.
            return std::hash< std::string >{}(std::to_string(x));
        }
    };

    template < typename S, typename T >
    struct hash< std::unordered_map< S, T > >
    {
        size_t operator()(const std::unordered_map< S, T > & x) const
        {
            // TODO: same order-independence issue as unordered_set.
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
    TODO("is_subset");
}

//-----------------------------------------------------------------------------
// Set union
//-----------------------------------------------------------------------------
template < typename T >
std::set< T > & operator|=(std::set< T > & X, const std::set< T > & Y)
{
    TODO("set union |= (std::set)");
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
    TODO("set union |= (std::unordered_set)");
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
    TODO("set intersection &= (std::set)");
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
    TODO("set intersection &= (std::unordered_set)");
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
    TODO("set difference -= (std::set)");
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
    TODO("set difference -= (std::unordered_set)");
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
    TODO("crossprod (std::set)");
}

template < typename T0, typename T1 >
std::unordered_set< std::pair< T0, T1 > > crossprod(
    const std::unordered_set< T0 > & X,
    const std::unordered_set< T1 > & Y)
{
    TODO("crossprod (std::unordered_set)");
}

//-----------------------------------------------------------------------------
// Powerset
//-----------------------------------------------------------------------------
template < typename T >
std::set< std::set< T > > powset(const std::set< T > & X)
{
    TODO("powset (std::set)");
}

template < typename T >
std::unordered_set< std::unordered_set< T > > powset(
    const std::unordered_set< T > & X)
{
    TODO("powset (std::unordered_set)");
}

#endif
