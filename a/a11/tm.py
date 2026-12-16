"""Single-tape Turing machine simulator and the TMs for Sipser 3.8 (b), (c), (d).

A TM is a dict {(state, symbol): (new_state, write, move)} with move 'L' or 'R'.
'_' is the blank. Moving left from the leftmost cell leaves the head there.
A missing transition means reject. Run `python tm.py` to test every machine
on all inputs up to a fixed length.
"""
import itertools

BLANK = '_'
ACCEPT, REJECT = 'qaccept', 'qreject'


def run(tm, w, start='q0', max_steps=10 ** 6):
    tape = list(w) or [BLANK]
    head, state = 0, start
    for _ in range(max_steps):
        if state in (ACCEPT, REJECT):
            return state == ACCEPT
        sym = tape[head]
        if (state, sym) not in tm:
            return False
        state, write, move = tm[(state, sym)]
        tape[head] = write
        if move == 'R':
            head += 1
            if head == len(tape):
                tape.append(BLANK)
        else:
            head = max(head - 1, 0)
    raise RuntimeError('too many steps')


def counting_tm(alphabet, round_):
    """TM deciding: the input can be split into rounds; each round crosses off
    one copy of each symbol in round_ (in order), and at the end nothing is left.

    The first cell is marked (symbol + '^') so the machine can find the left end.
    find_i : scan right from the left end for round_[i] and cross it off.
    rw_i   : move left to the marked first cell, then continue with find_i.
    rwc/chk: no round_[0] left; rewind and check every cell is crossed off.
    """
    syms = list(alphabet)
    tape = syms + [s + '^' for s in syms] + ['x', 'x^']
    m = len(round_)
    tm = {}
    tm[('q0', BLANK)] = (ACCEPT, BLANK, 'R')
    for s in syms:
        tm[('q0', s)] = ('find0', s + '^', 'L')       # mark first cell, stay there
    for i, target in enumerate(round_):
        nxt = 'rw%d' % ((i + 1) % m)
        for t in tape:
            if t in (target, target + '^'):
                tm[('find%d' % i, t)] = (nxt, 'x^' if t.endswith('^') else 'x', 'L')
            else:
                tm[('find%d' % i, t)] = ('find%d' % i, t, 'R')
        tm[('find%d' % i, BLANK)] = ('rwc', BLANK, 'L') if i == 0 else (REJECT, BLANK, 'R')
    for j in list(range(m)) + ['c']:
        st, after = 'rw%s' % j, ('find%s' % j if j != 'c' else 'chk')
        for t in tape:
            # at the marked first cell: move L (head stays) and start scanning
            tm[(st, t)] = (after, t, 'L') if t.endswith('^') else (st, t, 'L')
    for t in tape:
        tm[('chk', t)] = ('chk', t, 'R') if t in ('x', 'x^') else (REJECT, t, 'R')
    tm[('chk', BLANK)] = (ACCEPT, BLANK, 'R')
    return tm


def complete(tm, states, tape):
    """add explicit transitions to qreject so that swapping accept/reject works"""
    tm = dict(tm)
    for q in states:
        for t in tape:
            tm.setdefault((q, t), (REJECT, t, 'R'))
    return tm


def swap(tm):
    sw = {ACCEPT: REJECT, REJECT: ACCEPT}
    return {k: (sw.get(q, q), wr, mv) for k, (q, wr, mv) in tm.items()}


def states_of(tm):
    return sorted({q for q, _ in tm} - {ACCEPT, REJECT})


TM_B = counting_tm('01', ['1', '0', '0'])          # twice as many 0s as 1s
_tape01 = ['0', '1', '0^', '1^', 'x', 'x^', BLANK]
TM_C = swap(complete(TM_B, states_of(TM_B), _tape01))  # NOT twice as many 0s as 1s
TM_D = counting_tm('abc', ['a', 'b', 'c'])          # equal numbers of a's, b's, c's


def listing(tm):
    lines = []
    for (q, s), (r, wr, mv) in sorted(tm.items()):
        lines.append('%-6s %-3s -> %-8s %-3s %s' % (q, s, r, wr, mv))
    return '\n'.join(lines)


def test():
    cases = [
        (TM_B, '01', 10, lambda w: w.count('0') == 2 * w.count('1'), '3.8(b)'),
        (TM_C, '01', 10, lambda w: w.count('0') != 2 * w.count('1'), '3.8(c)'),
        (TM_D, 'abc', 7, lambda w: w.count('a') == w.count('b') == w.count('c'), '3.8(d)'),
    ]
    for tm, al, n, pred, name in cases:
        count = 0
        for k in range(n + 1):
            for t in itertools.product(al, repeat=k):
                w = ''.join(t)
                assert run(tm, w) == pred(w), (name, w)
                count += 1
        print('ok', name, 'tested on', count, 'inputs')


if __name__ == '__main__':
    test()
