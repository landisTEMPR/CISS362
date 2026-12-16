"""
DFA
yliow

Sigma - set of values of any type
      - values are ordered for the sake of printing
      - methods:
        - __eq__
        - __str__
Sigma element
      - methods:
        - __eq__ (technically only within the same Sigma set)
        - __str__
Word  - A list of values of any type.
        Values in the word are from Sigma.
        Null word is an empty list.
      - methods:
        - subclass of list
State - Any value (from a set).
      - Since values are from a set, need __eq__.
      - Assume states can be sorted (for the sake of printing)
Function (example: transtition):
      - dictionary

NOTE ON SET:
elements are X
* elements from Sigma
* tuples Sigma^*
* sets with elements from a finite set (Q, Sigma, etc)
membership for each element x in X or not in X must be fast.
So X is hashtable with (hash(x), x).
Need X to be mutable (for algorithms).
- add element x: need to check if (hash(x), x) in X
- remove element x: need to check if (hash(x), x) in X
- what if x in X is changed? need to perform remove and add

for display purposes need ordering.
- "basic" elements: basic type such as int, bool, etc.
- what aout q_{132}. The order is based on 132. -- allow user to specify order.
- for aggregate values such as set, frozenset, tuple, list: dictionary by
default
- what about nested and mixed [1, 2, [1, 2]? Basic before aggregate.
"""

import random; random.seed()
import copy, itertools, os, types, re
import collections


def IFELSE(b, x, y):
    if b: return x
    else: return y
    
def none_to_default(a, default):
    return IFELSE(a==None, default, copy.deepcopy(a))

def setstr(x):
    """ return string that looks like a set for an iterable """
    return '{%s}' % (', '.join([str(_) for _ in x]))


"""
===============================================================================
Set

NOTE:
    also can have order taken arg
    X = Set(['c','b','a']), i.e., 'c' < 'b' < 'a'
===============================================================================
"""

class FakeSet(list):
    def __init__(self, xs):
        list.__init__(self, xs)

def setcmp(x, y):
    if hasattr(x, "__len__") and len(x) != len(y):
        return len(x) - len(y)
    else:
        return cmp(x, y)


def deepsort(x):
    """
    Deep sort nested list/tuple/set/frozenset/Set
    Since set/frozenset/Set are not ordered, the values of such
    objects are taken out and converted to a FakeSet object
    which is actually a list.
    """
    if isinstance(x, tuple):
        return tuple([deepsort(_) for _ in x])
    elif isinstance(x, list):
        xs = [deepsort(_) for _ in x]
        return sorted(xs)
    elif isinstance(x, (set, frozenset, Set)):
        if isinstance(x, Set):
            if x.cmp:
                cmp_ = x.cmp
            else:
                cmp_ = cmp
        else:
            cmp_ = cmp
        xs = [deepsort(_) for _ in x]
        xs = sorted(xs, cmp_)
        return FakeSet(xs)
    else: # ??
        return x
        print("ERROR in pprint: Unhandled type")
        print("----->", x, type(x))
        raise ValueError("")

def strup(x):
    def IFELSE(b, x, y):
        if b: return x
        else: return y
        
    if isinstance(x, (str, int, float, bool)):
        #print("strup ... base")
        if isinstance(x, str):
            return IFELSE(x=='', '""', x)
        else:
            return x
    else:
        if isinstance(x, FakeSet):
            #print("111111")
            t = [strup(_) for _ in x]
            s = ', '.join([str(_) for _ in t])
            return '{%s}' % s
        elif isinstance(x, tuple):
            #print("tuple ...")
            return str(tuple(strup(_) for _ in x))
        elif isinstance(x, list):
            #print("list ...")
            return str([strup(_) for _ in x])
        else: # ??
            print("ERROR")
            print("----->", x, type(x))
        raise ValueError("?????")

def pprint(x):
    return strup(deepsort(x))

class Set(frozenset):
    """
    This is essentially frozenset with a cmp function.
    The cmp function is only used for display purposes.
    
    Constructor:
        X = Set([1,2,3])
        Y = Set([3,4,5,6])
        
    len(X)             |X|
    1 in X             1 is member of X
    1 not in X         1 is not member of X
    X.isdisjoint(Y)    X,Y are disjoint
    X <= Y             subset or eq
    X < Y              proper subset
    X >= Y             is superset
    X > Y              is proper superset

    X | Y              union
    X & Y              intersection
    X - Y              set difference
    X ^ Y              symmetric difference

    X.powerset_iter()  powerset iterator
    X.powerset()       powerset

    X.add(x)           add x to X
    X.remove(x)        remove x from X, exception raise if x not member of X
    X.discard(x)       remove x from X, no exception.
    X.clear()
    """

    def __init__(self,
                 xs=None,
                 cmp_=None # setcmp # TO BE USED FOR DISPLAY
                 ):
        frozenset.__init__(self, xs)
        if cmp_ == None:
            """
            ys = xs[:]
            def cmp_(x, y):
                print("cmp_:")
                print("  ys:", ys)
                print("  x:", x)
                print("  y:", y)
                return ys.index(x) - ys.index(y)
            """
            cmp_ = cmp
        self.cmp = cmp_
    
    def __repr__(self):
        """
        NOTE: Convert to list/tuple for the sake of
        dictionary order displaysorted(deepsort(self))
        """
        return pprint(self)
    
    def __mul__(self, X):
        """ Cross product """
        ts = itertools.product(self, X)
        ts = list(ts)
        return Set(ts)

    def powerset_iter(self):
        chain = itertools.chain
        combinations = itertools.combinations
        s = list(self)
        x = chain.from_iterable(combinations(s, r) for r in range(len(s) + 1))
        for _ in x:
            yield Set(_)

    def powerset(self):
        t = list(self.powerset_iter())
        #print("t:", t)
        return Set(list(self.powerset_iter()), cmp_=setcmp)

    def randelement(self):
        return random.sample(self, 1)[0]

    def randsubset(self, size=None):
        x = []
        for _ in self:
            if random.randrange(2) == 1:
                x.append(_)
        return Set(x)

Set = frozenset

#==============================================================================
# A tikz environment string (latex fragment) where the node placement and
# edge are computed by graphviz
#==============================================================================
def digraph_diagram(nodes,          # list/set
                    edges,          # dictionary d[node1, node2] = edge (str)
                    start=None,     # start node (for automata)
                    accepts=None,   # accept states (for automata)
                    nodelabel=None, # function to get node label from node
                    edgelabel=None, # function to get edge label from edge
                    filename=None,
                    width=None,
                    height=None,
                    pdf=True,
                    verbose=True):
    if accepts==None: accepts = []
    if nodelabel==None: nodelabel = lambda x:x
    if edgelabel==None: edgelabel = lambda x:x
    s = r'''digraph G {
size="4,4!";
splines=true;
overlap=scalexy;
//nodesep=0.6;
graph [overlap=false];
d2tdocpreamble="\usetikzlibrary{automata}";
d2ffigpreamble="\tikzstyle{every state}=[draw=very thick]";
node [style="state"];
edge [lblstyle="auto"];
'''
    if start:
        s += r'''
NONE [style="invis", fixedsize=true, width=0.1, height=0.1];
NONE -> %s [len="0.01", anodesep="0.1", weight=100];
%s [style="state"]
''' % (start, start)

    for q in nodes:
        if q in accepts:
            s += (r'%s [style="state,accepting",texlbl="%s"];' % (q, nodelabel(q))) + '\n'
        else:
            s += (r'%s [texlbl="%s"];' % (q, nodelabel(q))) + '\n'

    for (q1, q2), cs in edges.items():
        edgelabelstr = '%s' % (','.join(['%s' % edgelabel(c) for c in cs]))
        if q1 == q2: # loop ... minimize length
            s += (r'%s -> %s [texlbl="%s",len="0.01"];' % (q1, q2, edgelabelstr)) + '\n'
        else:
            s += (r'%s -> %s [texlbl="%s"];' % (q1, q2, edgelabelstr)) + '\n'

    if '.' in filename: filename = filename.split('.')[0]
    s += '}'
    open(filename + '.dot', "w").write(s)
    os.system('dot2tex --usepdflatex -ftikz -tmath --tikzedgelabels --preproc %s.dot | dot2tex -tmath --graphstyle=">= triangle 60" --prog=dot -ftikz > %s.tex' \
              % (filename, filename))
    s = open('%s.tex' % filename, 'r').read()
    if os.path.exists('%s.tex' % filename):
        open('%s.tex' % filename, 'w').write(s)
        if pdf:
            os.system('pdflatex %s.tex' % filename)
            if os.path.exists('%s.pdf' % filename):
                pass
                #os.system('xdg-open %s.pdf' % filename) # WARNING: hardcoding xdg-open
            else:
                print("ERROR: %s.pdf not found" % filename)
    else:
        print("ERROR: %s.tex not found" % filename)
        print("dot2tex is not installed or not working properly")

    s = open('%s.tex' % filename).read()
    s = s.split('% Start of code')[1].split('% End of code')[0]
    if width != None and height == None:
        s = r'''
\resizebox{%s}{!}{
%s
}
''' % (width, s)
    elif height != None and height == None:
        s = r'''
\resizebox{!}{%s}{%s}
''' % (height, s)
    open('%s-tikz.tex' % filename, 'w').write(r'''
\begin{center}%s\end{center}
''' % s)
    if verbose:
        print("Files generated")
        print("pdf                    :", "%s.pdf" % filename)
        print("latex                  :", "%s.tex" % filename)
        print("tikz (latex fragment)  :", "%s-tikz.tex" % filename)
    
    return s


def NODELABEL(q):
    p = re.compile('([a-zA-Z]+)([0-9]*)')
    s = p.search(q)
    if s:
        x = s.group(1)
        y = s.group(2)
        if x:
            if y:
                return '$%s_{%s}$' % (x, y)
            else:
                return '$%s$' % (x)
        else:
            return '${%s}$' % (y)
    else:
        return q

def EDGELABEL(q):
    return '$%s$' % q

def NODECMP(a, b):
    p = re.compile('([a-zA-Z]+)([0-9]*)')
    try:
        s0 = p.search(a)
        s1 = p.search(b)
        if s0 and s1:
            x = s0.group(2)
            y = s1.group(2)
            return int(x) - int(y)
        else:
            return a < b
    except:
        return a < b
    
#==============================================================================
# Automata
#==============================================================================
class Automata:
    def __init__(self,
                 Q=None,
                 S=None,
                 d=None,
                 start=None,
                 F=None,
                 nodelabel=None,
                 edgelabel=None):
        if Q == None: raise ValueError('\nQ cannot be None')
        if S == None: raise ValueError('\nS cannot be None')
        if d == None: raise ValueError('\nd cannot be None')
        if F == None: raise ValueError('\nF cannot be None')
        Q = Set(Q)
        S = Set(S)
        F = Set(F)
        nodelabel = IFELSE(nodelabel!=None, nodelabel, NODELABEL)
        edgelabel = IFELSE(edgelabel!=None, edgelabel, EDGELABEL)

        if len(Q) == 0: raise ValueError('\nQ is empty')
        if len(S) == 0: raise ValueError('\nS is empty')
        if not F.issubset(Q): raise ValueError('\nF is not subset of Q')
        if start not in Q: raise ValueError('\nstart is not in Q')
        if not (nodelabel==None or isinstance(nodelabel, (types.FunctionType, types.LambdaType))):
            raise ValueError('\nnodelabel is invalid')
        
        self.__Q = Q
        self.__S = S
        self.__d = d        
        self.__start = start
        self.__F = F
        self.__nodelabel = nodelabel
        self.__edgelabel = edgelabel
        
    def get_S(self): return self.__S
    def get_F(self): return self.__F
    def get_Q(self): return self.__Q
    def get_start(self): return self.__start
    def get_d(self): return self.__d
    def get_nodelabel(self): return self.__nodelabel
    def get_edgelabel(self): return self.__edgelabel

    def __repr__(self):
        def nodesetstr(x):
            y = list(x)
            y.sort(NODECMP)
            return setstr(y)
        
        Q = self.__Q # list(self.__Q); Q.sort(NODECMP)
        S = self.__S # list(self.__S); S.sort()
        F = self.__F # list(self.__F); F.sort(NODECMP)
        prod = itertools.product
        QxS = deepsort(Set(prod(Q, S)))
        start = self.__start
        d = self.__d
        return ">> Q    : " + Q + "\n" + \
               "S    : " + setstr(S) + "\n" + \
               "d    : {" + '\n        '.join(["%s: %s," % (k, IFELSE(isinstance(d[k],str), "%s" % d[k], d[k])) for k in QxS]) + "}\n" + \
               "start: " + IFELSE(isinstance(start, str), "%s" % start, start)   + "\n" + \
               "F    : " + setstr(F) + "\n"

#==============================================================================
# DFA
#==============================================================================
class DFA(Automata):
    """
    word = list of x in self.S (not string) and use '' as epsilons
    """

    def __init__(self,
                 Q=None,
                 S=None,
                 d=None,
                 start=None,
                 F=None,
                 nodelabel=None,
                 edgelabel=None):
        
        Automata.__init__(self,
                          Q=Q,
                          S=S,
                          d=d,
                          start=start,
                          F=F,
                          nodelabel=nodelabel,
                          edgelabel=nodelabel)
        
    def __repr__(self):
        Q = self.get_Q()
        S = self.get_S()
        F = self.get_F()
        start = self.get_start()
        d = self.get_d()
        prod = itertools.product
        QxS = Set(prod(Q, S)) #???
        keys = deepsort(QxS)
        
        print("keys:", end='')
        for x in list(keys):
            print(x, type(x))

        ret  = "Q    : %s\n" % Q
        ret += "S    : %s\n" % S

        # to convert FakedSet(...) to Set(...) recursively
        def f(x):
            if isinstance(x, tuple):
                return tuple(f(_) for _ in x)
            elif isinstance(x, list):
                # should not happen
                #print("list ... x:", x)
                return Set([f(_) for _ in x])
            elif isinstance(x, FakeSet):
                #print("FakeSet ... x:", x)
                return Set([f(_) for _ in x])
            else:
                return x
            
        tkeys = []
        for k in keys:
            """
            After deepsort ... Set are changed to FakedSet ... need to change back
            Is there are cleaner way to do this?
            """
            k = f(k)
            tkeys.append(k)
        keys = tkeys

        print(">>>>>>>> keys")
        for k in keys:
            print("k:", k)
            #print("--->", d[k])
        keywidth0 = max([len("%s" % k[0]) for k in keys])
        keywidth1 = max([len("%s" % k[1]) for k in keys])
        dstr = '\n        '.join(["%s: %s%s" % \
                                  (("(%s, %s)" % (str(k[0]).ljust(keywidth0), str(k[1]).ljust(keywidth1))),
                                   d[k],
                                   IFELSE(i < len(keys) - 1, ',', '')) \
                                  for i,k in enumerate(keys)])
        ret += "d    : {%s}\n" % dstr
        ret += "start: %s\n" % IFELSE(isinstance(start, str), "'%s'" % start, start)
        ret += "F    : %s\n" % F 
        return ret
    
    @staticmethod
    def rand(Qsize=4, Ssize=2, Fsize=1):
        Q = ["q%s" % i for i  in range(Qsize)]
        S = [chr(i + ord('a')) for i in range(Ssize)]
        start = "q0"
        d = {}
        for q in Q:
            for x in S:
                d[(q, x)] = random.choice(list(Q))
        x = Q[:]; random.shuffle(x); F = x[:Fsize]
        return DFA(S=S, Q=Q, start=start, d=d, F=F)
 
    def insert_Q(self, q): self.__Q.add(q)
    def insert_S(self, a): self.__S.add(a)
            
    def update_d(self, q, a, r):
        self.insert_Q(q); self.insert_S(a); self.insert_Q(r)
        self.__d[(q, a)] = r
            
    def get_IDs(self,
                word,
                q=None,
                process_epsilon=True):
        """ Returns list of IDs """
        if q == None: q = self.__start
        if isinstance(word, str):
            print("WARNING: s is a string ... converting to Word")
            word = Word(word)

        if len(word)==0: return [(q, word)]
        IDs = [(q, word)]
        while len(word) != 0:
            c, word = word[0], word[1:]
            if c == '': # WARNING: HARDCODING OF ''
                if process_epsilon:
                    IDs.append((q, word))
            else:
                q = self.__d[(q, c)]
                IDs.append((q, word))
        return IDs

    def accepts(self, word):
        IDs = self.get_IDs(word=word)
        q, s = IDs[-1]
        return (q in self.__F) and (s == [])

    def complete(self):
        # Complete Q,S
        Q, S = self.__Q[:], []
        Q.append[self.__start]
        for q, a in self.__d.keys():
            Q.append(q)
            S.append(a)
        self.__Q, self.__S = Q,S
        # If d is not complete, create a dummy state
        # and set d(q,c) to dummy.
        dummy_q = None
        for q, a in zip(Q, S):
            if not self.__d.has_key((q, a)):
                if not dummy_q:
                    dummy_q = "dummy"
                    self.__Q.append(dummy_q)
                self.__d[(q,a)] = dummy_q

    def diagram(self, filename=None, width=None, height=None, pdf=True, verbose=True):
        edges = {}
        for (q1,c), q2 in self.__d.items():
            if not edges.has_key((q1,q2)):
                edges[(q1,q2)] = []
            edges[(q1,q2)].append(c)
        if filename == None: filename = 'digraph-' + str(random.randrange(1000,10000))
        return digraph_diagram(nodes=self.__Q,
                               edges=edges,
                               start=self.__start, 
                               accepts=self.__F, 
                               nodelabel=self.get_nodelabel(),
                               edgelabel=self.get_edgelabel(),
                               filename=filename,
                               width=width,
                               height=height,
                               pdf=pdf,
                               verbose=verbose)

    def formal(self, filename=None):
        orderedF = [_ for _ in self.__orderedQ if _ in self.__F]
        QxS = itertools.product(self.__orderedQ, self.__orderedS)
        if filename==None: filename = 'formal-' + str(random.randrange(1000, 100000)) + '.tex'
        else:
            if not filename.endswith('.tex'): filename = filename + '.tex'
        s = r'''
\begin{align*}
\Sigma &= %s \\
Q      &= %s \\
\text{start state} &= %s \\
F      &= %s
\end{align*}''' % (r'\{ %s \}' % (','.join([_ for _ in self.__orderedS])),
                   r'\{ %s \}' % (','.join([self.__nodelabel(_).replace('$','') for _ in self.__orderedQ])),
                   self.__nodelabel(self.__start).replace('$',''),
                   r'\{ %s \}' % (','.join([self.__nodelabel(_).replace('$','') for _ in orderedF])),
                  )

        from latextool_basic import table
        d = self.__d
        t = table([(self.__nodelabel(q),
                    self.__edgelabel(c),
                    self.__nodelabel(d[(q,c)]))
                    for (q,c) in QxS],
                  col_headings = ['$q$', '$c$', '$\delta(q, c)$'])
        s += t
        open(filename, 'w').write(s)
        print("formal (latex fragment):", filename)

    def remove_unreachable(self):
        start = self.__start
        Q = list(self.__Q)
        F = list(self.__F)
        d = dict(self.__d)
        S = self.__S
        
        reached = []
        todo = list([start])
        done = []
        while len(todo) != 0:
            q, todo = todo[0], todo[1:]
            done.append(q)
            if q not in reached: reached.append(q)
            for c in S:
                q1 = d[(q,c)]
                if q1 not in done: todo.append(q1)
        Q = set(reached)
        F = set([_ for _ in F if _ in Q])
        d0 = dict(d)
        d = {}
        for (q1,c),q2 in d0.items():
            if q1 in Q:
                d[(q1, c)] = d0[(q1, c)]

        self.__orderedQ = [_ for _ in self.__orderedQ if _ in Q]
        self.__Q = set(self.__orderedQ)
        self.__F = set(F)
        self.__d = d

#==============================================================================
# Regular operators
#==============================================================================
def product(M1, M2):
    """ Intersection/product construction """
    S1 = M1.get_S()
    S2 = M2.get_S()
    if S1 != S2:
        raise ValueError('Cannot construct product of DFA because Sigmas are different: %s, %s' % (S1, S2))
    Q1 = M1.get_Q()
    Q2 = M2.get_Q()
    Q = list(itertools.product(Q1, Q2))
    F1 = M1.get_F()
    F2 = M2.get_F()
    F = list(itertools.product(F1, F2))
    start1 = M1.get_start()
    start2 = M2.get_start()
    start = (start1, start2)
    d1 = M1.get_d()
    d2 = M2.get_d()
    nodelabel1 = M1.get_nodelabel()
    nodelabel2 = M2.get_nodelabel()
    nodelabel = lambda x: '(%s,%s)' % (nodelabel1(x[0]), nodelabel2(x[1]))
    edgelabel = M1.get_edgelabel()
    return DFA(Q=Q,
               S=S1,
               d=d,
               start=start,
               F=F,
               nodelabel=nodelabel,
               edgelabel=edgelabel)

def complement(M):
    """ Complement construction """
    S = M.get_S()
    Q = M.get_Q()
    F = [_ for _ in Q if _ not in M.get_F()]
    start = M1.get_start()
    d = M.get_d()
    nodelabel = M.get_nodelabel()
    edgelabel = M.get_edgelabel()
    return DFA(Q=Q,
               S=S,
               d=d,
               start=start,
               F=F,
               nodelabel=nodelabel,
               edgelabel=edgelabel)

#==============================================================================
# Some standard DFAs
#==============================================================================
def DFA_length_mod(ks, n, S=['a', 'b']):
    """
    DFA for {x | len(x) congruent to number in ks mod n}
    """
    assert n > 0
    assert all(_ >= 0 for _ in ks)
    assert all(_ < n for _ in ks)
    
    Q = ['q%s' % i for i in range(n)]
    d = {}
    for c in S:
        for i in range(n):
            d[('q%s' % i, c)] = 'q%s' % ((i + 1) % n)
    start = 'q0'
    F = ['q%s' % i for i in ks]
    return DFA(S=S, Q=Q, start=start, d=d, F=F)

def DFA_word(w, S=['a', 'b']):
    """ DFA for accepting w """
    pass

def NFA_word(w, S=['a', 'b']):
    pass

#==============================================================================
# NFA
#==============================================================================
class NFA(Automata):
    """
    w in L(N) if

    w can be written as x0 x1 x2 x3 x4 ... xk (k>=0) such that

    x0, x1, ...., xk in Sigma union \{e\}
    exists r0, r1, ..., rk in Q
    r1 in d(r0, x0x1...xk)
    r2 in d(r1, x1x2...xk)
    r3 in d(r2, x2x3...xk)
    ...
    rk in d(rk-1, xk)
    """
    def __init__(self,
                 Q=None,
                 S=None,
                 d=None,
                 start=None,
                 F=None,
                 nodelabel=None,
                 edgelabel=None):
        if "" not in S:
            S.append("") # add case of set
        Automata.__init__(self,
                          Q=Q,
                          S=S,
                          d=d,
                          start=start,
                          F=F,
                          nodelabel=nodelabel,
                          edgelabel=nodelabel)
        S_ = self.get_S()
        Q_ = self.get_Q()
        for k in Q_ * S_:
            if not d.has_key(k):
                raise ValueError("\n\ntransition for %s is not defined\n" % str(k))
            
        # Change d(q,c) to sets in case it's a list/tuple
        for k,v in d.items():
            d[k] = Set(v)
    
    @staticmethod
    def rand(Qsize=4, Ssize=2, Fsize=1):
        Q = Set(["q%s" % i for i  in range(Qsize)])
        S = [chr(i + ord('a')) for i in range(Ssize)]
        S.append("")
        start = "q0"
        d = {}
        for q in Q:
            for x in S:
                d[(q, x)] = Q.randsubset()
        F = Q.randsubset()
        return NFA(S=S, Q=Q, start=start, d=d, F=F)

    def __repr__(self):
        def nodesetstr(x):
            y = list(x)
            y.sort(NODECMP)
            return setstr(y)
        
        Q = self.get_Q()
        S = self.get_S()
        F = self.get_F()
        prod = itertools.product
        QxS = Set(prod(Q, S))
        keys = deepsort(QxS) # ???

        '''
        print(">>>>>>")
        for k in keys:
            print(k)
        print()
        '''
        
        start = self.get_start() 
        d = self.get_d()

        ret  = "Q    : %s\n" % Q
        ret += "Se   : %s\n" % S 
        dstr = '\n        '.join(["(%s, %2s): %s%s" % \
                                  (k[0],
                                   IFELSE(k[1]=='', '""', k[1]),
                                   nodesetstr(d[k]),
                                   IFELSE(i < len(keys)-1, ',', '')
                                   ) \
                                  for i,k in enumerate(keys)])
        ret += "d    : {%s}\n" % dstr
        ret += "start: %s\n" % IFELSE(isinstance(start, str), "%s" % start, start)
        ret += "F    : %s\n" % F
        return ret
    
    def eclosure(self, S1):
        """ The epsilon closure of S1 """
        d = self.get_d()
        TODO = list(S1)
        ret = []
        while len(TODO) > 0:
            print("TODO:", TODO)
            tTODO = []
            for r in TODO:
                tTODO = [q for q in d[(r, "")] if q not in TODO and q not in ret]
            ret += TODO
            TODO = tTODO
        return Set(ret)

    def dfa(self):
        S = self.get_S()
        Q = self.get_Q()
        F = self.get_F()
        d = self.get_d()
        Q0 = Q.powerset()
        start0 = self.eclosure(Set([self.get_start()]))
        F0 = Set([X for X in Q0 if len(X & F) > 0])
        d0 = {}
        for q in Q0:
            for c in S:
                r = []
                for _ in q: r += d[(_, c)]
                r = self.eclosure(Set(r))
                d0[(q, c)] = r
        return DFA(Q=Q0,
                   S=[_ for _ in S if _ != ""],
                   d=d0,
                   start=start0,
                   F=F0,
                   nodelabel=None,
                   edgelabel=None)
                    
    def update_d(self, q, a, r):
        self.insert_Q(q); self.insert_S(a); self.insert_Q(r)
        self.__d[(q, a)] = r
            
    def get_IDs(self,
                word,
                q=None,
                process_epsilon=True):
        """ Returns list of IDs """
        if q == None: q = self.__start
        if isinstance(word, str):
            print("WARNING: s is a string ... converting to Word")
            word = Word(word)

        if len(word): return [(q, word)]
        IDs = [(q, word)]
        while len(word) != 0:
            c, word = word[0], word[1:]
            if c == '': # WARNING: HARDCODING OF ''
                if process_epsilon:
                    IDs.append((q, word))
            else:
                q = self.__d[(q, c)]
                IDs.append((q, word))
        return IDs

    def accepts(self, word):
        IDs = self.get_IDs(word=word)
        q, s = IDs[-1]
        return (q in self.__F) and (s == [])

    def diagram(self, filename=None, width=None, height=None):
        edges = {}
        for (q1,c), q2 in self.__d.items():
            if not edges.has_key((q1,q2)):
                edges[(q1,q2)] = []
            edges[(q1,q2)].append(c)
        if filename == None: filename = 'digraph-' + str(random.randrange(1000,10000))
        return digraph_diagram(nodes=self.__Q,
                               edges=edges,
                               start=self.__start, 
                               accepts=self.__F, 
                               nodelabel=self.get_nodelabel(),
                               edgelabel=self.get_edgelabel(),
                               filename=filename,
                               width=width,
                               height=height)

    def formal(self, filename=None):
        orderedF = [_ for _ in self.__orderedQ if _ in self.__F]
        QxS = itertools.product(self.__orderedQ, self.__orderedS)
        if filename==None: filename = 'formal-' + str(random.randrange(1000, 100000)) + '.tex'
        else:
            if not filename.endswith('.tex'): filename = filename + '.tex'
        s = r'''
\begin{align*}
\Sigma &= %s \\
Q      &= %s \\
\text{start state} &= %s \\
F      &= %s
\end{align*}''' % (r'\{ %s \}' % (','.join([_ for _ in self.__orderedS])),
                   r'\{ %s \}' % (','.join([self.__nodelabel(_).replace('$','') for _ in self.__orderedQ])),
                   self.__nodelabel(self.__start).replace('$',''),
                   r'\{ %s \}' % (','.join([self.__nodelabel(_).replace('$','') for _ in orderedF])),
                  )

        from latextool_basic import table
        d = self.__d
        t = table([(self.__nodelabel(q),
                    self.__edgelabel(c),
                    self.__nodelabel(d[(q,c)]))
                    for (q,c) in QxS],
                  col_headings = ['$q$', '$c$', '$\delta(q, c)$'])
        s += t
        open(filename, 'w').write(s)
        print("formal (latex fragment):", filename)

    def remove_unreachable(self):
        start = self.__start
        Q = list(self.__Q)
        F = list(self.__F)
        d = dict(self.__d)
        S = self.__S
        
        reached = []
        todo = list([start])
        done = []
        while len(todo) != 0:
            q, todo = todo[0], todo[1:]
            done.append(q)
            if q not in reached: reached.append(q)
            for c in S:
                q1 = d[(q,c)]
                if q1 not in done: todo.append(q1)
        Q = set(reached)
        F = set([_ for _ in F if _ in Q])
        d0 = dict(d)
        d = {}
        for (q1,c),q2 in d0.items():
            if q1 in Q:
                d[(q1, c)] = d0[(q1, c)]

        self.__orderedQ = [_ for _ in self.__orderedQ if _ in Q]
        self.__Q = set(self.__orderedQ)
        self.__F = set(F)
        self.__d = d


if __name__ == "__main__":

    """
    Qsize = 12
    Fsize = 3
    Ssize = 2
    while 1:
        dfa = DFA.rand(Qsize=Qsize, Fsize=Fsize, Ssize=Ssize)
        dfa.remove_unreachable()
        if len(dfa.get_Q()) == Qsize and len(dfa.get_F()) == Fsize: break

    print("DFA:\n%s" % dfa)
    dfa.diagram()

    s = "abbaaaabbb"
    print("s:", s)
    s = Word(s)
    print("s:", s)
    IDs = dfa.get_IDs(word=s)
    print("IDs:", IDs)
    print("|- ".join(["(%s, %s)\n" % (x, y) \
              for x,y in IDs]))
    print("Accepted?", dfa.accepts(word=s))

    X = dfa.get_S()
    N = 5

    for word in LANGpow(X, N):
        print('%10s:' % word, "Accepted?", dfa.accepts(word))

    dfa.formal()
    """

    """
    A = NFA(Q=['q0', 'q1', 'q2'],
            S=['a', 'b'],
            d={('q0', 'a'): ['q0'],
               ('q0', 'b'): ['q0'],
               ('q0', ''):  ['q0'],
               ('q1', 'a'): ['q0'],
               ('q1', 'b'): ['q0'],
               ('q1', ''):  ['q0'],
               ('q2', 'a'): ['q0'],
               ('q2', 'b'): ['q0'],
               ('q2', ''):  ['q0'],
               },
            start='q0',
            F=['q0','q1'],
            )
    print(NFA.rand(5, 2, 2))
    """

    
    N = NFA(Q=['q0', 'q1', 'q2'],
            S=['a', 'b'],
            d={('q0', 'a'): ['q0', 'q2'],
               ('q0', 'b'): [],
               ('q0', ''):  ['q1'],
               ('q1', 'a'): [],
               ('q1', 'b'): ['q0', 'q2'],
               ('q1', ''):  [],
               ('q2', 'a'): ['q1'],
               ('q2', 'b'): [],
               ('q2', ''):  [],
               },
            start='q0',
            F=['q2'],
            )
    print(N)
    #M = N.dfa()
    #print(M)

