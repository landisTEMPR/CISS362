#ifndef DFA_H
#define DFA_H

#include <vector>
#include <unordered_set>
#include <unordered_map>
#include "STL_util.h"

//=============================================================================
// DFA< S, Q >
//   S = type of the symbols in Sigma
//   Q = type of the states
//
// Example:
//   DFA< std::string, std::string > M(Sigma, Q, q0, F, delta);
//   M(w)       -> true iff M accepts w
//   M.IDs(w)   -> the computation as a vector of (state, remaining input)
//=============================================================================
template < typename S, typename Q >
class DFA
{
public:
    typedef std::unordered_set< S >                     Sigma_t;
    typedef std::unordered_set< Q >                     States_t;
    typedef std::unordered_map< std::pair< Q, S >, Q >  Delta_t;
    typedef std::vector< S >                            Word_t;
    typedef std::pair< Q, Word_t >                      ID_t;

    DFA(const Sigma_t & Sigma, const States_t & Q_, const Q & q0,
        const States_t & F, const Delta_t & delta)
        : Sigma_(Sigma), Q_(Q_), q0_(q0), F_(F), delta_(delta)
    {
        validate();
    }

    // Returns true iff the DFA accepts w.
    bool operator()(const Word_t & w) const
    {
        TODO("DFA::operator()");
    }

    // Returns the sequence of instantaneous descriptions, e.g. for w = abaa:
    //   (q0, [a, b, a, a]), (q0, [b, a, a]), (q1, [a, a]), ...
    std::vector< ID_t > IDs(const Word_t & w) const
    {
        TODO("DFA::IDs");
    }

    // delta(q, a)
    const Q & next(const Q & q, const S & a) const
    {
        return delta_.at({q, a});
    }

    const Sigma_t  & Sigma() const { return Sigma_; }
    const States_t & Q_set() const { return Q_; }
    const Q        & q0()    const { return q0_; }
    const States_t & F()     const { return F_; }
    const Delta_t  & delta() const { return delta_; }

    std::string to_string() const
    {
        return "DFA(Sigma=" + std::to_string(Sigma_) +
               ", Q=" + std::to_string(Q_) +
               ", q0=" + std::to_string(q0_) +
               ", F=" + std::to_string(F_) +
               ", delta=" + std::to_string(delta_) + ")";
    }

private:
    // Should throw std::invalid_argument if:
    //   - q0 is not in Q
    //   - F is not a subset of Q
    //   - the keys of delta are not exactly Q x Sigma
    //   - some value of delta is not in Q
    void validate() const
    {
        // TODO: DFA::validate (left empty so the skeleton can run)
    }

    Sigma_t  Sigma_;
    States_t Q_;
    Q        q0_;
    States_t F_;
    Delta_t  delta_;
};

template < typename S, typename Q >
std::ostream & operator<<(std::ostream & cout, const DFA< S, Q > & M)
{
    return cout << M.to_string();
}

//-----------------------------------------------------------------------------
// Closure operations on DFAs
//-----------------------------------------------------------------------------

// Complement: same DFA with F' = Q - F.
template < typename S, typename Q >
DFA< S, Q > complement(const DFA< S, Q > & M)
{
    TODO("complement");
}

// Intersection: product construction. States are pairs (p, q).
// Only build the pairs reachable from (q0_1, q0_2).
template < typename S, typename Q1, typename Q2 >
DFA< S, std::pair< Q1, Q2 > > intersection(const DFA< S, Q1 > & M1,
                                           const DFA< S, Q2 > & M2)
{
    TODO("intersection");
}

//-----------------------------------------------------------------------------
// Minimization
//   1. Remove states unreachable from q0.
//   2. Find equivalent states (table-filling / Moore, or Hopcroft).
//   3. Each new state is an equivalence class (a set of old states).
//-----------------------------------------------------------------------------
template < typename S, typename Q >
DFA< S, std::unordered_set< Q > > minimize(const DFA< S, Q > & M)
{
    TODO("minimize");
}

#endif
