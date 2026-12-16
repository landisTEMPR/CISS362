from latextool_basic import *
p = Plot()

d = positions(r"""
    A
    B
    C
D   E   N
    F
    G
  H I M
    J
    K
    L
""", xscale=0.7)
edges = {'A':['B'],
  'B':['C'],
  'C':['D', 'E', 'N'],
  'E':['F'],
  'F':['G'],
  'G':['H', 'I', 'M'],
  'I':['J'],
  'J':['K'],
  'K':['L'],
  }
labels = {'A':r'$E$',
  'B':r'$T$',
  'C':r'$F$',
  'D':r'\texttt{(}',
  'E':r'$E$',
  'F':r'$T$',
  'G':r'$F$',
  'H':r'\texttt{(}',
  'I':r'$E$',
  'J':r'$T$',
  'K':r'$F$',
  'L':r'\texttt{a}',
  'M':r'\texttt{)}',
  'N':r'\texttt{)}',
}

def draw(p, d, edges):
    rects = {}
    for k,(x,y) in d.items():
        rects[k] = Rect(x0=x, y0=y-0.3, x1=x, y1=y+0.3, label=labels[k],
                        name=k, linecolor='white')
        p += rects[k]
    for k,v in edges.items():
        for _ in v:
            p += Line(points=[rects[k].bottom(), rects[_].top()])

draw(p, d, edges)
print(p)

