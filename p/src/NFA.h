#ifndef NFA_H
#define NFA_H

#include <vector>
#include <stdexcept>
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
        States_t X = eclose({q0_});
        for (const auto & a : w) X = step(X, a);
        return !(X & F_).empty();
    }

    // Sequence of (current set of states, remaining input).
    std::vector< ID_t > IDs(const Word_t & w) const
    {
        std::vector< ID_t > ids;
        States_t X = eclose({q0_});
        ids.push_back({X, w});
        for (size_t i = 0; i < w.size(); ++i)
        {
            X = step(X, w[i]);
            ids.push_back({X, Word_t(w.begin() + i + 1, w.end())});
        }
        return ids;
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
        States_t closure(X);
        std::vector< Q > stack(X.begin(), X.end());
        while (!stack.empty())
        {
            Q q = stack.back();
            stack.pop_back();
            for (const auto & p : next(q, epsilon_))
                if (closure.insert(p).second) stack.push_back(p);
        }
        return closure;
    }

    // eclose( union of next(q, a) for q in X )
    States_t step(const States_t & X, const S & a) const
    {
        States_t Y;
        for (const auto & q : X) Y |= next(q, a);
        return eclose(Y);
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
        if (!is_member(q0_, Q_))
            throw std::invalid_argument("NFA: q0 is not in Q");
        if (!is_subset(F_, Q_))
            throw std::invalid_argument("NFA: F is not a subset of Q");
        if (is_member(epsilon_, Sigma_))
            throw std::invalid_argument("NFA: epsilon is in Sigma");
        for (const auto & kv : delta_)
        {
            const Q & q = kv.first.first;
            const S & a = kv.first.second;
            if (!is_member(q, Q_))
                throw std::invalid_argument(
                    "NFA: delta has state " + std::to_string(q) + " not in Q");
            if (!(a == epsilon_ || is_member(a, Sigma_)))
                throw std::invalid_argument(
                    "NFA: delta has symbol " + std::to_string(a) +
                    " not in Sigma");
            if (!is_subset(kv.second, Q_))
                throw std::invalid_argument(
                    "NFA: a value of delta is not a subset of Q");
        }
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

// { (tag, q) : q in X }
template < typename Q >
std::unordered_set< std::pair< int, Q > > tag_states_(
    int tag, const std::unordered_set< Q > & X)
{
    std::unordered_set< std::pair< int, Q > > Y;
    for (const auto & q : X) Y.insert({tag, q});
    return Y;
}

// Adds N's states and transitions to (states, delta), tagged with tag.
template < typename S, typename Q >
void copy_tagged_(const NFA< S, Q > & N, int tag,
                  std::unordered_set< std::pair< int, Q > > & states,
                  typename NFA< S, std::pair< int, Q > >::Delta_t & delta)
{
    states |= tag_states_(tag, N.Q_set());
    for (const auto & kv : N.delta())
        delta[{{tag, kv.first.first}, kv.first.second}] |=
            tag_states_(tag, kv.second);
}

template < typename S, typename Q >
void check_same_epsilon_(const NFA< S, Q > & N1, const NFA< S, Q > & N2)
{
    if (!(N1.epsilon() == N2.epsilon()))
        throw std::invalid_argument("the NFAs use different epsilons");
}

// New start state (0, Q{}) with epsilon-moves to both old start states.
template < typename S, typename Q >
NFA< S, std::pair< int, Q > > nfa_union(const NFA< S, Q > & N1,
                                        const NFA< S, Q > & N2)
{
    typedef std::pair< int, Q > P;
    check_same_epsilon_(N1, N2);
    const S & eps = N1.epsilon();

    std::unordered_set< P > states;
    typename NFA< S, P >::Delta_t delta;
    copy_tagged_(N1, 1, states, delta);
    copy_tagged_(N2, 2, states, delta);

    P start(0, Q{});
    states.insert(start);
    delta[{start, eps}] = {P(1, N1.q0()), P(2, N2.q0())};

    return NFA< S, P >(N1.Sigma() | N2.Sigma(), states, start,
                       tag_states_(1, N1.F()) | tag_states_(2, N2.F()),
                       delta, eps);
}

// Epsilon-moves from every final state of N1 to the start state of N2.
template < typename S, typename Q >
NFA< S, std::pair< int, Q > > nfa_concat(const NFA< S, Q > & N1,
                                         const NFA< S, Q > & N2)
{
    typedef std::pair< int, Q > P;
    check_same_epsilon_(N1, N2);
    const S & eps = N1.epsilon();

    std::unordered_set< P > states;
    typename NFA< S, P >::Delta_t delta;
    copy_tagged_(N1, 1, states, delta);
    copy_tagged_(N2, 2, states, delta);

    for (const auto & f : N1.F())
        delta[{P(1, f), eps}].insert(P(2, N2.q0()));

    return NFA< S, P >(N1.Sigma() | N2.Sigma(), states, P(1, N1.q0()),
                       tag_states_(2, N2.F()), delta, eps);
}

// New final start state (0, Q{}) with an epsilon-move to the old start
// state, and epsilon-moves from every old final state back to the old start.
template < typename S, typename Q >
NFA< S, std::pair< int, Q > > nfa_star(const NFA< S, Q > & N)
{
    typedef std::pair< int, Q > P;
    const S & eps = N.epsilon();

    std::unordered_set< P > states;
    typename NFA< S, P >::Delta_t delta;
    copy_tagged_(N, 1, states, delta);

    P start(0, Q{});
    states.insert(start);
    delta[{start, eps}].insert(P(1, N.q0()));
    for (const auto & f : N.F())
        delta[{P(1, f), eps}].insert(P(1, N.q0()));

    std::unordered_set< P > finals = tag_states_(1, N.F());
    finals.insert(start);
    return NFA< S, P >(N.Sigma(), states, start, finals, delta, eps);
}

//-----------------------------------------------------------------------------
// Conversions
//-----------------------------------------------------------------------------

// DFA -> NFA: delta'(q, a) = { delta(q, a) }.
// epsilon is the value the NFA uses for epsilon (must not be in Sigma).
template < typename S, typename Q >
NFA< S, Q > to_NFA(const DFA< S, Q > & M, const S & epsilon)
{
    typename NFA< S, Q >::Delta_t delta;
    for (const auto & kv : M.delta()) delta[kv.first].insert(kv.second);
    return NFA< S, Q >(M.Sigma(), M.Q_set(), M.q0(), M.F(), delta, epsilon);
}

// NFA -> DFA (powerset / subset construction).
// Start from eclose({q0}) and BFS over the reachable subsets only.
// A subset is final iff it contains a final state of N.
// (The empty set shows up as a dead state when needed, so delta is total.)
template < typename S, typename Q >
DFA< S, std::unordered_set< Q > > to_DFA(const NFA< S, Q > & N)
{
    typedef std::unordered_set< Q > P;
    typename DFA< S, P >::States_t states, finals;
    typename DFA< S, P >::Delta_t delta;

    P start = N.eclose({N.q0()});
    std::vector< P > todo;
    states.insert(start);
    todo.push_back(start);
    while (!todo.empty())
    {
        P X = todo.back();
        todo.pop_back();
        if (!(X & N.F()).empty()) finals.insert(X);
        for (const auto & a : N.Sigma())
        {
            P Y = N.step(X, a);
            delta[{X, a}] = Y;
            if (states.insert(Y).second) todo.push_back(Y);
        }
    }
    return DFA< S, P >(N.Sigma(), states, start, finals, delta);
}

#endif
