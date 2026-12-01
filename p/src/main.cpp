// Test driver for the automata library.
// Build and run:  make run
//
// Each test is wrapped in run_test(). If the test calls an unfinished
// function, it is reported as [TODO] and the remaining tests still run.

#include <iostream>
#include <functional>
#include <string>
#include "STL_util.h"
#include "DFA.h"
#include "NFA.h"
#include "Regex.h"
#include "CFG.h"
#include "PDA.h"

int num_pass = 0, num_fail = 0, num_todo = 0;

void run_test(const std::string & name, const std::function< void() > & f)
{
    std::cout << "=== " << name << " ===\n";
    try
    {
        f();
    }
    catch (const todo_error & e)
    {
        std::cout << "[TODO] " << e.what() << "\n\n";
        ++num_todo;
        return;
    }
    catch (const std::exception & e)
    {
        std::cout << "[ERROR] " << e.what() << "\n\n";
        ++num_fail;
        return;
    }
    std::cout << '\n';
}

// Prints PASS/FAIL for one check.
void check(const std::string & what, bool ok)
{
    std::cout << (ok ? "  PASS  " : "  FAIL  ") << what << '\n';
    (ok ? num_pass : num_fail)++;
}

void check_eq(const std::string & what, const std::string & got,
              const std::string & expected)
{
    check(what + " -> " + got, got == expected);
    if (got != expected) std::cout << "        expected " << expected << '\n';
}

//=============================================================================
// STL_util tests
//=============================================================================
void test_to_string()
{
    check_eq("int",            std::to_string(42), "42");
    check_eq("char",           std::to_string('a'), "a");
    check_eq("const char *",   std::to_string("hello world"), "hello world");
    check_eq("pair<int,int>",  std::to_string(std::make_pair(42, 43)), "(42, 43)");
    check_eq("pair<int,char>", std::to_string(std::make_pair(42, 'a')), "(42, a)");
    check_eq("pair<pair,int>",
             std::to_string(std::make_pair(std::make_pair(42, 43), 44)),
             "((42, 43), 44)");
    check_eq("vector<int>",
             std::to_string(std::vector< int >{2, 3, 5}), "[2, 3, 5]");
    check_eq("vector<string>",
             std::to_string(std::vector< std::string >{"ab", "cd", "ef"}),
             "[ab, cd, ef]");
    check_eq("vector<pair>",
             std::to_string(std::vector< std::pair< int, int > >{{1, 2}, {3, 4}}),
             "[(1, 2), (3, 4)]");
    check_eq("list<int>",
             std::to_string(std::list< int >{1, 2}), "[1, 2]");
    check_eq("set<int>",
             std::to_string(std::set< int >{3, 1, 2}), "{1, 2, 3}");
    check_eq("unordered_set<int> (1 elem)",
             std::to_string(std::unordered_set< int >{7}), "{7}");
    check_eq("unordered_map<int,int> (1 elem)",
             std::to_string(std::unordered_map< int, int >{{1, 2}}), "{1:2}");

    // Unordered containers print their elements sorted by string, so the
    // output does not depend on hash order.
    check_eq("unordered_set<int>",
             std::to_string(std::unordered_set< int >{3, 1, 2}), "{1, 2, 3}");
    check_eq("unordered_map<pair,int>",
             std::to_string(std::unordered_map< std::pair< int, int >, int >{
                 {{44, 3}, 4}, {{42, 1}, 2}, {{43, 2}, 3}}),
             "{(42, 1):2, (43, 2):3, (44, 3):4}");
}

void test_to_string_nested()
{
    check_eq("vector<pair<int,unordered_set>>",
             std::to_string(
                 std::vector< std::pair< int, std::unordered_set< int > > >{
                     {1, {3, 2}}, {4, {}}}),
             "[(1, {2, 3}), (4, {})]");
    check_eq("unordered_set<unordered_set>",
             std::to_string(
                 std::unordered_set< std::unordered_set< int > >{{2, 1}, {3}}),
             "{{1, 2}, {3}}");
    check_eq("pair<string,vector<set>>",
             std::to_string(std::make_pair(
                 std::string("x"),
                 std::vector< std::set< char > >{{'b', 'a'}, {}})),
             "(x, [{a, b}, {}])");
}

void test_hash()
{
    typedef std::unordered_set< int > IS;
    // Equal sets MUST hash equally, even if built in a different order.
    IS a{1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12};
    IS b{12, 11, 10, 9, 8, 7, 6, 5, 4, 3, 2, 1};
    b.rehash(64);
    check("a == b", a == b);
    check("hash(a) == hash(b)", std::hash< IS >{}(a) == std::hash< IS >{}(b));

    std::unordered_set< IS > SS{{1, 2}, {2, 3}};
    check("{{1,2},{2,3}} contains {2,1}", is_member(IS{2, 1}, SS));

    // A pair containing a set must hash the same way too (DFA states built
    // by to_DFA/minimize are sets, and delta's keys are (set, symbol)).
    typedef std::pair< IS, int > P;
    check("hash((a, 0)) == hash((b, 0))",
          std::hash< P >{}(P(a, 0)) == std::hash< P >{}(P(b, 0)));
}

void test_set_ops()
{
    typedef std::unordered_set< int > IS;
    IS X{1, 2, 3}, Y{2, 3, 4};
    check("X | Y", (X | Y) == IS{1, 2, 3, 4});
    check("X & Y", (X & Y) == IS{2, 3});
    check("X - Y", (X - Y) == IS{1});
    check("is_subset({2,3}, X)", is_subset(IS{2, 3}, X));
    check("|X x Y| == 9", crossprod(X, Y).size() == 9);
    check("|P(X)| == 8", powset(X).size() == 8);
    check("!is_subset(X, Y)", !is_subset(X, Y));
    check("X - X is empty", (X - X).empty());

    typedef std::set< int > OS;
    OS A{1, 2, 3}, B{2, 3, 4};
    check("set: A | B", (A | B) == OS{1, 2, 3, 4});
    check("set: A & B", (A & B) == OS{2, 3});
    check("set: A - B", (A - B) == OS{1});
    check("set: is_subset({2,3}, A)", is_subset(OS{2, 3}, A));
    check("set: |A x B| == 9", crossprod(A, B).size() == 9);
    check_eq("set: P({1,2})", std::to_string(powset(OS{1, 2})),
             "{{}, {1}, {1, 2}, {2}}");
}

//=============================================================================
// DFA tests (example from the handout, page 16)
//=============================================================================
typedef std::string S_t;
typedef std::string Q_t;

DFA< S_t, Q_t > handout_dfa()
{
    S_t a = "a", b = "b";
    Q_t q0 = "q0", q1 = "q1", q2 = "q2";
    DFA< S_t, Q_t >::Delta_t delta;
    delta[{q0, a}] = q0;
    delta[{q0, b}] = q1;
    delta[{q1, a}] = q1;
    delta[{q1, b}] = q2;
    delta[{q2, a}] = q0;
    delta[{q2, b}] = q2;
    return DFA< S_t, Q_t >({a, b}, {q0, q1, q2}, q0, {q2}, delta);
}

void test_dfa()
{
    auto M = handout_dfa();
    check("M rejects abaa", !M({"a", "b", "a", "a"}));
    check("M accepts abb",  M({"a", "b", "b"}));

    std::cout << "  IDs(abaa):\n";
    for (auto & id : M.IDs({"a", "b", "a", "a"}))
        std::cout << "    " << id << '\n';
}

void test_dfa_other_types()
{
    // Even number of a's AND even number of b's over {'a', 'b'}.
    // States are (number of a's mod 2, number of b's mod 2).
    typedef std::pair< int, int > P;
    DFA< char, P >::States_t Q;
    DFA< char, P >::Delta_t delta;
    for (int i = 0; i < 2; ++i)
        for (int j = 0; j < 2; ++j)
        {
            Q.insert({i, j});
            delta[{{i, j}, 'a'}] = {1 - i, j};
            delta[{{i, j}, 'b'}] = {i, 1 - j};
        }
    DFA< char, P > M({'a', 'b'}, Q, {0, 0}, {{0, 0}}, delta);
    check("M accepts empty word", M({}));
    check("M accepts abab",       M({'a', 'b', 'a', 'b'}));
    check("M rejects aab",        !M({'a', 'a', 'b'}));
    check("minimize(M) has 4 states", minimize(M).Q_set().size() == 4);

    // A bad DFA must be rejected by validate().
    bool threw = false;
    try
    {
        DFA< char, P > bad({'a', 'b'}, Q, {5, 5}, {}, delta);
    }
    catch (const std::invalid_argument &) { threw = true; }
    check("q0 not in Q throws invalid_argument", threw);
}

void test_dfa_ops()
{
    auto M = handout_dfa();
    auto C = complement(M);
    check("complement accepts abaa", C({"a", "b", "a", "a"}));
    check("complement rejects abb",  !C({"a", "b", "b"}));

    auto I = intersection(M, C);
    check("M & ~M accepts nothing (abb)", !I({"a", "b", "b"}));
    check("M & ~M accepts nothing (abaa)", !I({"a", "b", "a", "a"}));

    auto m = minimize(M);
    check("minimize keeps abb", m({"a", "b", "b"}));

    // "ends in b" over {a, b}, built with duplicate states (A ~ C, B ~ D) and
    // an unreachable state E. The minimal DFA has 2 states.
    DFA< S_t, Q_t >::Delta_t delta;
    delta[{"A", "a"}] = "C"; delta[{"A", "b"}] = "D";
    delta[{"B", "a"}] = "C"; delta[{"B", "b"}] = "D";
    delta[{"C", "a"}] = "A"; delta[{"C", "b"}] = "B";
    delta[{"D", "a"}] = "A"; delta[{"D", "b"}] = "B";
    delta[{"E", "a"}] = "E"; delta[{"E", "b"}] = "E";
    DFA< S_t, Q_t > M2({"a", "b"}, {"A", "B", "C", "D", "E"}, "A", {"B", "D"},
                       delta);
    auto m2 = minimize(M2);
    check("minimize(M2) has 2 states", m2.Q_set().size() == 2);
    check("minimize(M2) accepts aab",  m2({"a", "a", "b"}));
    check("minimize(M2) rejects aba",  !m2({"a", "b", "a"}));
    std::cout << "  minimize(M2) = " << m2 << '\n';
}

//=============================================================================
// NFA tests
//=============================================================================
// NFA over {0, 1} for strings ending in 1. Epsilon is "".
NFA< S_t, Q_t > ends_in_1()
{
    NFA< S_t, Q_t >::Delta_t delta;
    delta[{"p", "0"}] = {"p"};
    delta[{"p", "1"}] = {"p", "q"};
    return NFA< S_t, Q_t >({"0", "1"}, {"p", "q"}, "p", {"q"}, delta, "");
}

void test_nfa()
{
    auto N = ends_in_1();
    check("N accepts 001", N({"0", "0", "1"}));
    check("N rejects 010", !N({"0", "1", "0"}));
}

void test_nfa_ops()
{
    auto N = ends_in_1();
    check("union accepts 1",      nfa_union(N, N)({"1"}));
    check("concat accepts 11",    nfa_concat(N, N)({"1", "1"}));
    check("star accepts empty",   nfa_star(N)({}));
    check("to_DFA accepts 101",   to_DFA(N)({"1", "0", "1"}));
    check("to_NFA(DFA) agrees",   to_NFA(handout_dfa(), std::string(""))({"a", "b", "b"}));

    check("union rejects 0",      !nfa_union(N, N)({"0"}));
    check("concat rejects 1",     !nfa_concat(N, N)({"1"}));
    check("concat rejects 10",    !nfa_concat(N, N)({"1", "0"}));
    check("concat accepts 0101",  nfa_concat(N, N)({"0", "1", "0", "1"}));
    check("star accepts 011",     nfa_star(N)({"0", "1", "1"}));
    check("star rejects 0",       !nfa_star(N)({"0"}));
    check("to_DFA rejects 10",    !to_DFA(N)({"1", "0"}));
    check("to_NFA(DFA) rejects abaa",
          !to_NFA(handout_dfa(), std::string(""))({"a", "b", "a", "a"}));
}

void test_nfa_epsilon()
{
    // 0*1 using an epsilon-move:  s -0-> s,  s -eps-> t,  t -1-> u.
    NFA< S_t, Q_t >::Delta_t delta;
    delta[{"s", "0"}] = {"s"};
    delta[{"s", ""}]  = {"t"};
    delta[{"t", "1"}] = {"u"};
    NFA< S_t, Q_t > N({"0", "1"}, {"s", "t", "u"}, "s", {"u"}, delta, "");

    check("eclose({s}) == {s, t}",
          N.eclose({"s"}) == NFA< S_t, Q_t >::States_t{"s", "t"});
    check("N accepts 1",    N({"1"}));
    check("N accepts 001",  N({"0", "0", "1"}));
    check("N rejects 0",    !N({"0"}));
    check("N rejects 10",   !N({"1", "0"}));
    check("to_DFA(N) accepts 001", to_DFA(N)({"0", "0", "1"}));
    check("to_DFA(N) rejects 10",  !to_DFA(N)({"1", "0"}));

    std::cout << "  IDs(001):\n";
    for (auto & id : N.IDs({"0", "0", "1"}))
        std::cout << "    " << id << '\n';
}

//=============================================================================
// Regex tests
//=============================================================================
void test_regex()
{
    typedef Regex< char > R;
    R a = R::symbol('a'), b = R::symbol('b'), c = R::symbol('c');
    R r = (a | b).star() + c;                // (a+b)*c
    std::cout << "  r = " << r << '\n';
    check("r accepts abc", r({'a', 'b', 'c'}));
    check("r rejects ab",  !r({'a', 'b'}));

    auto N = to_NFA(r, {'a', 'b', 'c'}, '\0');
    check("to_NFA(r) accepts c", N({'c'}));

    auto r2 = to_regex(N);
    check("to_regex(to_NFA(r)) accepts bac", r2({'b', 'a', 'c'}));
    check("to_regex(to_NFA(r)) rejects ca",  !r2({'c', 'a'}));
    check("to_NFA(r) rejects ab", !N({'a', 'b'}));

    check("empty set rejects empty word", !R::empty_set()({}));
    check("epsilon accepts empty word",   R::epsilon()({}));
    check("a* accepts aaa",  a.star()({'a', 'a', 'a'}));
    check("a* rejects ab",   !a.star()({'a', 'b'}));
}

//=============================================================================
// CFG / CYK tests
//=============================================================================
void test_cyk()
{
    // CNF grammar for { a^n b^n : n >= 1 }:
    //   S -> AT | AB,  T -> SB,  A -> a,  B -> b
    CFG< std::string > G({"S", "T", "A", "B"}, {"a", "b"},
                         {{"S", {"A", "T"}}, {"S", {"A", "B"}},
                          {"T", {"S", "B"}},
                          {"A", {"a"}}, {"B", {"b"}}},
                         "S");
    check("G is CNF",           G.is_CNF());
    check("cyk accepts aabb",   cyk(G, {"a", "a", "b", "b"}));
    check("cyk rejects aab",    !cyk(G, {"a", "a", "b"}));
    check("cyk rejects empty word", !cyk(G, {}));

    // { a^n b^n : n >= 0 } in CNF, with start -> epsilon:
    //   S0 -> epsilon | AT | AB,  S -> AT | AB,  T -> SB,  A -> a,  B -> b
    CFG< std::string > G0({"S0", "S", "T", "A", "B"}, {"a", "b"},
                          {{"S0", {}}, {"S0", {"A", "T"}}, {"S0", {"A", "B"}},
                           {"S", {"A", "T"}}, {"S", {"A", "B"}},
                           {"T", {"S", "B"}},
                           {"A", {"a"}}, {"B", {"b"}}},
                          "S0");
    check("G0 is CNF",              G0.is_CNF());
    check("cyk accepts empty word", cyk(G0, {}));
    check("cyk accepts ab",         cyk(G0, {"a", "b"}));

    // S -> aSb | epsilon is not in CNF.
    CFG< std::string > H({"S"}, {"a", "b"},
                         {{"S", {"a", "S", "b"}}, {"S", {}}}, "S");
    check("H is not CNF", !H.is_CNF());
    bool threw = false;
    try { cyk(H, {"a", "b"}); }
    catch (const std::invalid_argument &) { threw = true; }
    check("cyk on non-CNF grammar throws", threw);
}

//=============================================================================
// PDA tests
//=============================================================================
void test_pda()
{
    // PDA for { 0^n 1^n : n >= 0 }, accept by final state. Epsilon is "".
    typedef PDA< std::string, std::string, std::string > P;
    P::Delta_t delta;
    delta[{"q0", {"0", "Z"}}] = {{"q0", {"X", "Z"}}};
    delta[{"q0", {"0", "X"}}] = {{"q0", {"X", "X"}}};
    delta[{"q0", {"1", "X"}}] = {{"q1", {}}};
    delta[{"q1", {"1", "X"}}] = {{"q1", {}}};
    delta[{"q0", {"",  "Z"}}] = {{"q2", {"Z"}}};
    delta[{"q1", {"",  "Z"}}] = {{"q2", {"Z"}}};
    P M({"0", "1"}, {"X", "Z"}, {"q0", "q1", "q2"}, "q0", "Z", {"q2"},
        delta, "");
    check("PDA accepts 0011", M({"0", "0", "1", "1"}));
    check("PDA rejects 001",  !M({"0", "0", "1"}));
    check("PDA accepts empty word", M({}));
    check("PDA rejects 0101", !M({"0", "1", "0", "1"}));

    // Same language, accept by empty stack: pop Z at the end instead of
    // moving to a final state.
    P::Delta_t delta2;
    delta2[{"q0", {"0", "Z"}}] = {{"q0", {"X", "Z"}}};
    delta2[{"q0", {"0", "X"}}] = {{"q0", {"X", "X"}}};
    delta2[{"q0", {"1", "X"}}] = {{"q1", {}}};
    delta2[{"q1", {"1", "X"}}] = {{"q1", {}}};
    delta2[{"q0", {"",  "Z"}}] = {{"q0", {}}};
    delta2[{"q1", {"",  "Z"}}] = {{"q1", {}}};
    P E({"0", "1"}, {"X", "Z"}, {"q0", "q1"}, "q0", "Z", {}, delta2, "",
        P::Mode::EMPTY_STACK);
    check("empty-stack PDA accepts 0011",  E({"0", "0", "1", "1"}));
    check("empty-stack PDA accepts empty", E({}));
    check("empty-stack PDA rejects 001",   !E({"0", "0", "1"}));
    check("empty-stack PDA rejects 011",  !E({"0", "1", "1"}));

    // An epsilon-move that pushes forever: (q0, eps, Z) -> (q0, ZZ).
    // The only way to accept is to read one "a". Must not hang.
    P::Delta_t delta3;
    delta3[{"q0", {"",  "Z"}}] = {{"q0", {"Z", "Z"}}};
    delta3[{"q0", {"a", "Z"}}] = {{"q1", {"Z"}}};
    P L({"a"}, {"Z"}, {"q0", "q1"}, "q0", "Z", {"q1"}, delta3, "");
    check("looping PDA accepts a",      L({"a"}));
    check("looping PDA rejects aa",     !L({"a", "a"}));
    check("looping PDA rejects empty",  !L({}));
}

int main()
{
    run_test("std::to_string", test_to_string);
    run_test("to_string (nested)", test_to_string_nested);
    run_test("std::hash",      test_hash);
    run_test("set operations", test_set_ops);
    run_test("DFA",            test_dfa);
    run_test("DFA (other types)", test_dfa_other_types);
    run_test("DFA operations", test_dfa_ops);
    run_test("NFA",            test_nfa);
    run_test("NFA operations", test_nfa_ops);
    run_test("NFA (epsilon)",  test_nfa_epsilon);
    run_test("Regex",          test_regex);
    run_test("CYK",            test_cyk);
    run_test("PDA",            test_pda);

    std::cout << "passed: " << num_pass
              << "  failed: " << num_fail
              << "  todo: " << num_todo << '\n';
    return num_fail == 0 ? 0 : 1;
}
