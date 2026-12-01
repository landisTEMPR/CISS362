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

    // These print in hash order, so just eyeball them:
    std::cout << "  unordered_map<pair,int>: "
              << std::unordered_map< std::pair< int, int >, int >{
                     {{42, 1}, 2}, {{43, 2}, 3}, {{44, 3}, 4}} << '\n';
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
}

// TODO: test to_string on deeper mixtures, e.g. vector< pair< int, unordered_set< int > > >.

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

    // TODO: test the std::set versions of |, &, -, crossprod, powset too.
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

// TODO: add a DFA test whose states are NOT strings, e.g. Q = std::pair< int, int >
//       or std::unordered_set< std::string >, and symbols of another type (char, int).

void test_dfa_ops()
{
    auto M = handout_dfa();
    auto C = complement(M);
    check("complement accepts abaa", C({"a", "b", "a", "a"}));

    auto I = intersection(M, C);
    check("M & ~M accepts nothing (abb)", !I({"a", "b", "b"}));

    auto m = minimize(M);
    check("minimize keeps abb", m({"a", "b", "b"}));

    // TODO: test minimize on a DFA that actually has equivalent states and
    //       check the number of states in the result.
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

    // TODO: test an NFA with epsilon-moves, and test union/concat/star on
    //       inputs they should REJECT, not just accept.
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

    // TODO: test the empty word and a grammar that is not in CNF.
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

    // TODO: test the empty word, accept-by-empty-stack mode, and a PDA with
    //       an epsilon-loop that pushes forever (must not hang).
}

int main()
{
    run_test("std::to_string", test_to_string);
    run_test("std::hash",      test_hash);
    run_test("set operations", test_set_ops);
    run_test("DFA",            test_dfa);
    run_test("DFA operations", test_dfa_ops);
    run_test("NFA",            test_nfa);
    run_test("NFA operations", test_nfa_ops);
    run_test("Regex",          test_regex);
    run_test("CYK",            test_cyk);
    run_test("PDA",            test_pda);

    std::cout << "passed: " << num_pass
              << "  failed: " << num_fail
              << "  todo: " << num_todo << '\n';
    return num_fail == 0 ? 0 : 1;
}
