#ifndef DFA_H
#define DFA_H

#include <vector>
#include <stdexcept>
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
        Q q = q0_;
        for (const auto & a : w) q = next(q, a);
        return is_member(q, F_);
    }

    // Returns the sequence of instantaneous descriptions, e.g. for w = abaa:
    //   (q0, [a, b, a, a]), (q0, [b, a, a]), (q1, [a, a]), ...
    std::vector< ID_t > IDs(const Word_t & w) const
    {
        std::vector< ID_t > ids;
        Q q = q0_;
        ids.push_back({q, w});
        for (size_t i = 0; i < w.size(); ++i)
        {
            q = next(q, w[i]);
            ids.push_back({q, Word_t(w.begin() + i + 1, w.end())});
        }
        return ids;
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
        if (!is_member(q0_, Q_))
            throw std::invalid_argument("DFA: q0 is not in Q");
        if (!is_subset(F_, Q_))
            throw std::invalid_argument("DFA: F is not a subset of Q");
        // Every key in Q x Sigma is present and there are exactly |Q||Sigma|
        // keys, so the keys are exactly Q x Sigma.
        if (delta_.size() != Q_.size() * Sigma_.size())
            throw std::invalid_argument("DFA: keys of delta are not Q x Sigma");
        for (const auto & q : Q_)
            for (const auto & a : Sigma_)
            {
                auto p = delta_.find({q, a});
                if (p == delta_.end())
                    throw std::invalid_argument(
                        "DFA: delta(" + std::to_string(q) + ", " +
                        std::to_string(a) + ") is missing");
                if (!is_member(p->second, Q_))
                    throw std::invalid_argument(
                        "DFA: delta(" + std::to_string(q) + ", " +
                        std::to_string(a) + ") is not in Q");
            }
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
    return DFA< S, Q >(M.Sigma(), M.Q_set(), M.q0(), M.Q_set() - M.F(),
                       M.delta());
}

// Intersection: product construction. States are pairs (p, q).
// Only build the pairs reachable from (q0_1, q0_2).
template < typename S, typename Q1, typename Q2 >
DFA< S, std::pair< Q1, Q2 > > intersection(const DFA< S, Q1 > & M1,
                                           const DFA< S, Q2 > & M2)
{
    typedef std::pair< Q1, Q2 > P;
    if (M1.Sigma() != M2.Sigma())
        throw std::invalid_argument("intersection: the DFAs have different alphabets");

    typename DFA< S, P >::States_t states, finals;
    typename DFA< S, P >::Delta_t delta;
    P start(M1.q0(), M2.q0());
    std::vector< P > todo;
    states.insert(start);
    todo.push_back(start);
    while (!todo.empty())
    {
        P p = todo.back();
        todo.pop_back();
        if (is_member(p.first, M1.F()) && is_member(p.second, M2.F()))
            finals.insert(p);
        for (const auto & a : M1.Sigma())
        {
            P r(M1.next(p.first, a), M2.next(p.second, a));
            delta[{p, a}] = r;
            if (states.insert(r).second) todo.push_back(r);
        }
    }
    return DFA< S, P >(M1.Sigma(), states, start, finals, delta);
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
    typedef std::unordered_set< Q > C;   // an equivalence class

    // 1. States reachable from q0 (BFS).
    std::vector< Q > reach;
    std::unordered_set< Q > seen;
    reach.push_back(M.q0());
    seen.insert(M.q0());
    for (size_t i = 0; i < reach.size(); ++i)
        for (const auto & a : M.Sigma())
        {
            const Q & p = M.next(reach[i], a);
            if (seen.insert(p).second) reach.push_back(p);
        }

    // 2. Moore's algorithm. block[q] is the number of q's class. Start with
    //    the two classes F and Q - F, then split by the classes the states
    //    move to, until the number of classes stops growing.
    std::vector< S > sigma(M.Sigma().begin(), M.Sigma().end());
    std::unordered_map< Q, int > block;
    for (const auto & q : reach) block[q] = is_member(q, M.F()) ? 1 : 0;
    size_t num_blocks = 0;
    while (true)
    {
        // signature of q = (class of q, class of delta(q, a) for each a)
        std::unordered_map< std::vector< int >, int > ids;
        std::unordered_map< Q, int > new_block;
        for (const auto & q : reach)
        {
            std::vector< int > sig;
            sig.push_back(block[q]);
            for (const auto & a : sigma) sig.push_back(block[M.next(q, a)]);
            auto p = ids.find(sig);
            if (p == ids.end()) p = ids.insert({sig, (int) ids.size()}).first;
            new_block[q] = p->second;
        }
        block = new_block;
        if (ids.size() == num_blocks) break;
        num_blocks = ids.size();
    }

    // 3. Build the DFA whose states are the classes.
    std::vector< C > classes(num_blocks);
    for (const auto & q : reach) classes[block[q]].insert(q);

    typename DFA< S, C >::States_t states(classes.begin(), classes.end());
    typename DFA< S, C >::States_t finals;
    typename DFA< S, C >::Delta_t delta;
    for (const auto & c : classes)
    {
        const Q & rep = *c.begin();   // all states in c behave the same
        if (is_member(rep, M.F())) finals.insert(c);
        for (const auto & a : M.Sigma())
            delta[{c, a}] = classes[block[M.next(rep, a)]];
    }
    return DFA< S, C >(M.Sigma(), states, classes[block[M.q0()]], finals,
                       delta);
}

#endif
