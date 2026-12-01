#ifndef NFA_H
#define NFA_H

#include <vector>
#include <unordered_set>
#include <unordered_map>
#include "STL_util.h"
#include "DFA.h"

//=============================================================================
// NFA< S, Q >  (with epsilon transitions)
//   S = type of the symbols in Sigma
//   Q = type of the states
//
// Epsilon is a special value of type S passed to the constructor. It must NOT
// be in Sigma. An epsilon-move from q to p is stored as delta[{q, epsilon}].
//
// Example:
//   NFA< std::string, std::string > N(Sigma, Q, q0, F, delta, "");
//   N(w)   -> true iff N accepts w
//=============================================================================
template < typename S, typename Q >
class NFA
{
public:
    typedef std::unordered_set< S >                     Sigma_t;
    typedef std::unordered_set< Q >                     States_t;
    typedef std::unordered_map< std::pair< Q, S >,
                                std::unordered_set< Q > > Delta_t;
    typedef std::vector< S >                            Word_t;
    typedef std::pair< States_t, Word_t >               ID_t;

    NFA(const Sigma_t & Sigma, const States_t & Q_, const Q & q0,
        const States_t & F, const Delta_t & delta, const S & epsilon)
        : Sigma_(Sigma), Q_(Q_), q0_(q0), F_(F), delta_(delta),
          epsilon_(epsilon)
    {
        validate();
    }

    // Returns true iff the NFA accepts w.
    bool operator()(const Word_t & w) const
    {
        TODO("NFA::operator()");
    }

    // Sequence of (current set of states, remaining input).
    std::vector< ID_t > IDs(const Word_t & w) const
    {
        TODO("NFA::IDs");
    }

    // delta(q, a), or the empty set if there is no transition.
    States_t next(const Q & q, const S & a) const
    {
        auto p = delta_.find({q, a});
        return p == delta_.end() ? States_t() : p->second;
    }

    // All states reachable from X using only epsilon-moves (including X).
    States_t eclose(const States_t & X) const
    {
        TODO("NFA::eclose");
    }

    // eclose( union of next(q, a) for q in X )
    States_t step(const States_t & X, const S & a) const
    {
        TODO("NFA::step");
    }

    const Sigma_t  & Sigma()   const { return Sigma_; }
    const States_t & Q_set()   const { return Q_; }
    const Q        & q0()      const { return q0_; }
    const States_t & F()       const { return F_; }
    const Delta_t  & delta()   const { return delta_; }
    const S        & epsilon() const { return epsilon_; }

    std::string to_string() const
    {
        return "NFA(Sigma=" + std::to_string(Sigma_) +
               ", Q=" + std::to_string(Q_) +
               ", q0=" + std::to_string(q0_) +
               ", F=" + std::to_string(F_) +
               ", delta=" + std::to_string(delta_) + ")";
    }

private:
    // Should throw std::invalid_argument if q0 not in Q, F not a subset of Q,
    // epsilon in Sigma, a key of delta not in Q x (Sigma + {epsilon}), or a
    // value of delta not a subset of Q.
    void validate() const
    {
        // TODO: NFA::validate (left empty so the skeleton can run)
    }

    Sigma_t  Sigma_;
    States_t Q_;
    Q        q0_;
    States_t F_;
    Delta_t  delta_;
    S        epsilon_;
};

template < typename S, typename Q >
std::ostream & operator<<(std::ostream & cout, const NFA< S, Q > & N)
{
    return cout << N.to_string();
}

//-----------------------------------------------------------------------------
// Closure operations on NFAs
//
// The two NFAs may use the same state names, so the result tags every state
// with an int to keep them apart:
//   (0, q)  -- new states you add (e.g. a new start state; use Q{} for q)
//   (1, q)  -- states from N1
//   (2, q)  -- states from N2
//-----------------------------------------------------------------------------
template < typename S, typename Q >
NFA< S, std::pair< int, Q > > nfa_union(const NFA< S, Q > & N1,
                                        const NFA< S, Q > & N2)
{
    TODO("nfa_union");
}

template < typename S, typename Q >
NFA< S, std::pair< int, Q > > nfa_concat(const NFA< S, Q > & N1,
                                         const NFA< S, Q > & N2)
{
    TODO("nfa_concat");
}

template < typename S, typename Q >
NFA< S, std::pair< int, Q > > nfa_star(const NFA< S, Q > & N)
{
    TODO("nfa_star");
}

//-----------------------------------------------------------------------------
// Conversions
//-----------------------------------------------------------------------------

// DFA -> NFA: delta'(q, a) = { delta(q, a) }.
// epsilon is the value the NFA uses for epsilon (must not be in Sigma).
template < typename S, typename Q >
NFA< S, Q > to_NFA(const DFA< S, Q > & M, const S & epsilon)
{
    TODO("to_NFA(DFA)");
}

// NFA -> DFA (powerset / subset construction).
// Start from eclose({q0}) and BFS over the reachable subsets only.
// A subset is final iff it contains a final state of N.
template < typename S, typename Q >
DFA< S, std::unordered_set< Q > > to_DFA(const NFA< S, Q > & N)
{
    TODO("to_DFA(NFA)");
}

#endif
