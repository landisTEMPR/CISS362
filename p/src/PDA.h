#ifndef PDA_H
#define PDA_H

#include <vector>
#include <unordered_set>
#include <unordered_map>
#include "STL_util.h"

//=============================================================================
// PDA< S, Q, G >
//   S = type of input symbols
//   Q = type of states
//   G = type of stack symbols
//
// A move reads (state q, input a or epsilon, stack top X), pops X, and
// non-deterministically picks one (p, gamma): go to p and push gamma.
// gamma[0] becomes the new top of the stack; gamma = [] means pop only.
//
//   delta[{q, {a, X}}] = { {p, gamma}, ... }
//
// Acceptance mode is either FINAL_STATE or EMPTY_STACK.
//=============================================================================
template < typename S, typename Q, typename G >
class PDA
{
public:
    enum class Mode { FINAL_STATE, EMPTY_STACK };

    typedef std::unordered_set< S >                      Sigma_t;
    typedef std::unordered_set< G >                      Gamma_t;
    typedef std::unordered_set< Q >                      States_t;
    typedef std::pair< Q, std::pair< S, G > >            Key_t;   // (q, (a, X))
    typedef std::pair< Q, std::vector< G > >             Move_t;  // (p, gamma)
    typedef std::unordered_map< Key_t,
                                std::unordered_set< Move_t > > Delta_t;
    typedef std::vector< S >                             Word_t;
    typedef std::vector< G >                             Stack_t; // [0] = top
    // ID = (state, (remaining input, stack))
    typedef std::pair< Q, std::pair< Word_t, Stack_t > > ID_t;

    PDA(const Sigma_t & Sigma, const Gamma_t & Gamma, const States_t & Q_,
        const Q & q0, const G & Z0, const States_t & F, const Delta_t & delta,
        const S & epsilon, Mode mode = Mode::FINAL_STATE)
        : Sigma_(Sigma), Gamma_(Gamma), Q_(Q_), q0_(q0), Z0_(Z0), F_(F),
          delta_(delta), epsilon_(epsilon), mode_(mode)
    {
        validate();
    }

    // Returns true iff the PDA accepts w.
    // Suggestion: BFS over IDs starting at (q0, (w, [Z0])). Keep a visited set
    // and a bound on stack size so epsilon-moves can't loop forever.
    bool operator()(const Word_t & w) const
    {
        TODO("PDA::operator()");
    }

    // All IDs reachable in exactly one move from id.
    std::vector< ID_t > next_IDs(const ID_t & id) const
    {
        TODO("PDA::next_IDs");
    }

    const Sigma_t  & Sigma()   const { return Sigma_; }
    const Gamma_t  & Gamma()   const { return Gamma_; }
    const States_t & Q_set()   const { return Q_; }
    const Q        & q0()      const { return q0_; }
    const G        & Z0()      const { return Z0_; }
    const States_t & F()       const { return F_; }
    const Delta_t  & delta()   const { return delta_; }
    const S        & epsilon() const { return epsilon_; }
    Mode             mode()    const { return mode_; }

private:
    // Should throw std::invalid_argument on bad input (q0 not in Q,
    // Z0 not in Gamma, F not a subset of Q, bad keys/values in delta, ...).
    void validate() const
    {
        // TODO: PDA::validate (left empty so the skeleton can run)
    }

    Sigma_t  Sigma_;
    Gamma_t  Gamma_;
    States_t Q_;
    Q        q0_;
    G        Z0_;
    States_t F_;
    Delta_t  delta_;
    S        epsilon_;
    Mode     mode_;
};

#endif
