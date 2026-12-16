#ifndef PDA_H
#define PDA_H

#include <algorithm>
#include <deque>
#include <vector>
#include <stdexcept>
#include <unordered_set>
#include <unordered_map>
#include "STL_util.h"

/// @file PDA.h
/// @brief Nondeterministic pushdown automata, accepting by final state or by
///        empty stack.

//=============================================================================
/// @brief A nondeterministic pushdown automaton
///        P = (Sigma, Gamma, Q, q0, Z0, F, delta).
///
/// A move reads (state q, input a or epsilon, stack top X), pops X, and
/// non-deterministically picks one (p, gamma): go to p and push gamma.
/// gamma[0] becomes the new top of the stack; gamma = [] means pop only.
/// @code
/// delta[{q, {a, X}}] = { {p, gamma}, ... }
/// @endcode
/// The acceptance mode is either FINAL_STATE or EMPTY_STACK.
///
/// @tparam S Type of the input symbols (and of epsilon).
/// @tparam Q Type of the states.
/// @tparam G Type of the stack symbols.
//=============================================================================
template < typename S, typename Q, typename G >
class PDA
{
public:
    /// How the PDA accepts: by ending in a final state, or by emptying its stack.
    enum class Mode { FINAL_STATE, EMPTY_STACK };

    typedef std::unordered_set< S >                      Sigma_t;   ///< The input alphabet.
    typedef std::unordered_set< G >                      Gamma_t;   ///< The stack alphabet.
    typedef std::unordered_set< Q >                      States_t;  ///< A set of states.
    typedef std::pair< Q, std::pair< S, G > >            Key_t;   ///< (q, (a, X))
    typedef std::pair< Q, std::vector< G > >             Move_t;  ///< (p, gamma)
    typedef std::unordered_map< Key_t,
                                std::unordered_set< Move_t > > Delta_t;  ///< delta: key -> set of moves.
    typedef std::vector< S >                             Word_t;    ///< An input word.
    typedef std::vector< G >                             Stack_t; ///< A stack. [0] = top
    // ID = (state, (remaining input, stack))
    typedef std::pair< Q, std::pair< Word_t, Stack_t > > ID_t;  ///< (state, (remaining input, stack)).

    /// @brief Builds a PDA and checks that it is valid.
    /// @param Sigma The input alphabet.
    /// @param Gamma The stack alphabet.
    /// @param Q_ The set of states.
    /// @param q0 The start state.
    /// @param Z0 The symbol on the stack at the start.
    /// @param F The final states (unused when @p mode is EMPTY_STACK).
    /// @param delta The transition function.
    /// @param epsilon The value of S that stands for "read nothing".
    /// @param mode FINAL_STATE (the default) or EMPTY_STACK.
    /// @throws std::invalid_argument if q0 is not in Q, Z0 is not in Gamma,
    ///         F is not a subset of Q, epsilon is in Sigma, or delta uses a
    ///         state, input symbol or stack symbol that is not declared.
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
    /// @brief Runs the PDA on a word.
    ///
    /// Breadth-first search over instantaneous descriptions starting at
    /// (q0, (w, [Z0])). A visited set and a cap on the stack height keep
    /// epsilon-moves from making the search run forever.
    ///
    /// @param w The input word.
    /// @return True iff some sequence of moves reads all of @p w and accepts.
    bool operator()(const Word_t & w) const
    {
        // A generous cap on the stack height. Without it, an epsilon-move
        // that keeps pushing would make the search run forever.
        size_t max_push = 1;
        for (const auto & kv : delta_)
            for (const auto & m : kv.second)
                max_push = std::max(max_push, m.second.size());
        const size_t bound =
            (w.size() + 1) * (Q_.size() * Gamma_.size() + 1) * max_push + 1;

        ID_t start(q0_, {w, Stack_t{Z0_}});
        std::unordered_set< ID_t > visited;
        std::deque< ID_t > queue;
        visited.insert(start);
        queue.push_back(start);
        while (!queue.empty())
        {
            ID_t id = queue.front();
            queue.pop_front();
            if (accepting(id)) return true;
            for (const auto & next : next_IDs(id))
            {
                if (next.second.second.size() > bound) continue;
                if (visited.insert(next).second) queue.push_back(next);
            }
        }
        return false;
    }

    /// @brief Lists every ID one move away.
    /// @param id An instantaneous description (state, (input, stack)).
    /// @return All IDs reachable in exactly one move from @p id, by an
    ///         epsilon-move or by reading the next input symbol.
    std::vector< ID_t > next_IDs(const ID_t & id) const
    {
        std::vector< ID_t > ids;
        const Q       & q     = id.first;
        const Word_t  & w     = id.second.first;
        const Stack_t & stack = id.second.second;
        if (stack.empty()) return ids;   // no move without a stack top
        const G & X = stack[0];

        // Moves on input a, leaving rest unread: pop X, push gamma.
        auto add_moves = [&](const S & a, const Word_t & rest)
        {
            auto p = delta_.find({q, {a, X}});
            if (p == delta_.end()) return;
            for (const auto & m : p->second)
            {
                Stack_t s(m.second);
                s.insert(s.end(), stack.begin() + 1, stack.end());
                ids.push_back({m.first, {rest, s}});
            }
        };

        add_moves(epsilon_, w);
        if (!w.empty()) add_moves(w[0], Word_t(w.begin() + 1, w.end()));
        return ids;
    }

    const Sigma_t  & Sigma()   const { return Sigma_; }    ///< The input alphabet.
    const Gamma_t  & Gamma()   const { return Gamma_; }    ///< The stack alphabet.
    const States_t & Q_set()   const { return Q_; }        ///< The set of states.
    const Q        & q0()      const { return q0_; }       ///< The start state.
    const G        & Z0()      const { return Z0_; }       ///< The initial stack symbol.
    const States_t & F()       const { return F_; }        ///< The final states.
    const Delta_t  & delta()   const { return delta_; }    ///< The transition function.
    const S        & epsilon() const { return epsilon_; }  ///< The value used for epsilon.
    Mode             mode()    const { return mode_; }     ///< The acceptance mode.

private:
    // Should throw std::invalid_argument on bad input (q0 not in Q,
    // Z0 not in Gamma, F not a subset of Q, bad keys/values in delta, ...).
    void validate() const
    {
        if (!is_member(q0_, Q_))
            throw std::invalid_argument("PDA: q0 is not in Q");
        if (!is_member(Z0_, Gamma_))
            throw std::invalid_argument("PDA: Z0 is not in Gamma");
        if (!is_subset(F_, Q_))
            throw std::invalid_argument("PDA: F is not a subset of Q");
        if (is_member(epsilon_, Sigma_))
            throw std::invalid_argument("PDA: epsilon is in Sigma");
        for (const auto & kv : delta_)
        {
            const Q & q = kv.first.first;
            const S & a = kv.first.second.first;
            const G & X = kv.first.second.second;
            if (!is_member(q, Q_))
                throw std::invalid_argument("PDA: delta has a state not in Q");
            if (!(a == epsilon_ || is_member(a, Sigma_)))
                throw std::invalid_argument("PDA: delta has a symbol not in Sigma");
            if (!is_member(X, Gamma_))
                throw std::invalid_argument("PDA: delta has a stack symbol not in Gamma");
            for (const auto & m : kv.second)
            {
                if (!is_member(m.first, Q_))
                    throw std::invalid_argument("PDA: delta moves to a state not in Q");
                for (const auto & Y : m.second)
                    if (!is_member(Y, Gamma_))
                        throw std::invalid_argument("PDA: delta pushes a symbol not in Gamma");
            }
        }
    }

    // Accepting IDs: all input read, and in a final state (FINAL_STATE) or
    // with an empty stack (EMPTY_STACK).
    bool accepting(const ID_t & id) const
    {
        if (!id.second.first.empty()) return false;
        return mode_ == Mode::FINAL_STATE ? is_member(id.first, F_)
                                          : id.second.second.empty();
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
