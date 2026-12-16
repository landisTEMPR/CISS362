// A short tour of the automata library. Each section builds one kind of
// machine, runs it on a few words and prints what happened.
// Build and run:  make example
//
// main.cpp is the test suite. This file is only meant to be read alongside
// the design document, as a starting point for your own programs.

#include <iostream>
#include <string>
#include "STL_util.h"
#include "DFA.h"
#include "NFA.h"
#include "Regex.h"
#include "CFG.h"
#include "PDA.h"

// Turns "abba" into the word {'a', 'b', 'b', 'a'}.
std::vector< char > word(const std::string & s)
{
    return std::vector< char >(s.begin(), s.end());
}

int main()
{
    std::cout << std::boolalpha;

    //-------------------------------------------------------------------------
    // 1. A DFA for binary numbers divisible by 3. The state is the value read
    //    so far mod 3; reading bit b takes state r to (2r + b) mod 3.
    //-------------------------------------------------------------------------
    DFA< char, int >::Delta_t delta;
    for (int r = 0; r < 3; ++r)
    {
        delta[{r, '0'}] = (2 * r) % 3;
        delta[{r, '1'}] = (2 * r + 1) % 3;
    }
    DFA< char, int > div3({'0', '1'}, {0, 1, 2}, 0, {0}, delta);

    std::cout << "1. DFA: binary numbers divisible by 3\n";
    for (const char * w : {"110", "111", "1001"})
        std::cout << "   " << w << " -> " << div3(word(w)) << '\n';
    std::cout << "   trace of 110:\n";
    for (const auto & id : div3.IDs(word("110")))
        std::cout << "     " << id << '\n';

    //-------------------------------------------------------------------------
    // 2. An NFA for "the third symbol from the end is a", then the subset
    //    construction and minimization. The NFA guesses where that a is.
    //-------------------------------------------------------------------------
    NFA< char, int >::Delta_t nd;
    nd[{0, 'a'}] = {0, 1};
    nd[{0, 'b'}] = {0};
    nd[{1, 'a'}] = {2}; nd[{1, 'b'}] = {2};
    nd[{2, 'a'}] = {3}; nd[{2, 'b'}] = {3};
    NFA< char, int > N({'a', 'b'}, {0, 1, 2, 3}, 0, {3}, nd, '\0');

    auto D = to_DFA(N);
    auto m = minimize(D);
    std::cout << "\n2. NFA -> DFA -> minimal DFA\n"
              << "   NFA states: " << N.Q_set().size()
              << ", DFA states: " << D.Q_set().size()
              << ", minimal: " << m.Q_set().size() << '\n';
    for (const char * w : {"abb", "bab", "aaab"})
        std::cout << "   " << w << " -> NFA " << N(word(w))
                  << ", DFA " << D(word(w)) << '\n';

    //-------------------------------------------------------------------------
    // 3. DFA closure operations: binary numbers with an even number of 1s
    //    that are NOT divisible by 3. Both DFAs must share the alphabet.
    //-------------------------------------------------------------------------
    DFA< char, int >::Delta_t pd;
    pd[{0, '0'}] = 0; pd[{0, '1'}] = 1;
    pd[{1, '0'}] = 1; pd[{1, '1'}] = 0;
    DFA< char, int > even1s({'0', '1'}, {0, 1}, 0, {0}, pd);
    auto both = intersection(even1s, complement(div3));
    std::cout << "\n3. even number of 1s AND not divisible by 3\n";
    for (const char * w : {"101", "11", "1010"})
        std::cout << "   " << w << " -> " << both(word(w)) << '\n';

    //-------------------------------------------------------------------------
    // 4. Regular expressions: match directly, or convert to an NFA and back.
    //-------------------------------------------------------------------------
    typedef Regex< char > R;
    R a = R::symbol('a'), b = R::symbol('b');
    R r = (a | b).star() + a + b + b;                    // (a+b)*abb
    auto T = to_NFA(r, {'a', 'b'}, '\0');
    std::cout << "\n4. Regex r = " << r << '\n'
              << "   Thompson NFA states: " << T.Q_set().size()
              << ", minimal DFA states: " << minimize(to_DFA(T)).Q_set().size()
              << '\n';
    for (const char * w : {"abb", "babb", "abba"})
        std::cout << "   " << w << " -> regex " << r(word(w))
                  << ", NFA " << T(word(w)) << '\n';

    //-------------------------------------------------------------------------
    // 5. A CNF grammar for balanced parentheses, tested with CYK.
    //    S -> LR | LT | SS,  T -> SR,  L -> (,  R -> )
    //-------------------------------------------------------------------------
    CFG< char > G({'S', 'T', 'L', 'R'}, {'(', ')'},
                  {{'S', {'L', 'R'}}, {'S', {'L', 'T'}}, {'S', {'S', 'S'}},
                   {'T', {'S', 'R'}},
                   {'L', {'('}}, {'R', {')'}}},
                  'S');
    std::cout << "\n5. CYK: balanced parentheses (CNF: " << G.is_CNF() << ")\n";
    for (const char * w : {"(())()", "(()", ")("})
        std::cout << "   " << w << " -> " << cyk(G, word(w)) << '\n';

    //-------------------------------------------------------------------------
    // 6. A PDA for the same language: push X on '(', pop it on ')', and
    //    accept by empty stack after popping the bottom marker Z.
    //-------------------------------------------------------------------------
    typedef PDA< char, char, char > P;
    P::Delta_t sd;
    sd[{'q', {'(', 'Z'}}] = {{'q', {'X', 'Z'}}};
    sd[{'q', {'(', 'X'}}] = {{'q', {'X', 'X'}}};
    sd[{'q', {')', 'X'}}] = {{'q', {}}};
    sd[{'q', {'\0', 'Z'}}] = {{'q', {}}};
    P M({'(', ')'}, {'X', 'Z'}, {'q'}, 'q', 'Z', {}, sd, '\0',
        P::Mode::EMPTY_STACK);
    std::cout << "\n6. PDA: balanced parentheses (accept by empty stack)\n";
    for (const char * w : {"(())()", "(()", ")("})
        std::cout << "   " << w << " -> " << M(word(w)) << '\n';

    return 0;
}
