from latextool_basic import *
p = Plot()
m = [[r'$\{A,C\}$', r'$\{A,C\}$', r'$\{B\}$', r'$\{A,C\}$', r'$\{A,C\}$', r'$\{B\}$'],
     [r'$\{A\}$', r'$\{S\}$', r'$\{C,S\}$', r'$\{A\}$', r'$\{S\}$', r''],
     [r'$\{S\}$', r'$\{A,B\}$', r'$\{B,C,S\}$', r'$\{S\}$', r'', r''],
     [r'$\{A,B,S\}$', r'$\{A,B,C,S\}$', r'$\{B,C\}$', r'', r'', r''],
     [r'$\{A,B,C,S\}$', r'$\{A,B,C,S\}$', r'', r'', r'', r''],
     [r'$\{A,B,C,S\}$', r'', r'', r'', r'', r'']]
cyk(p, m, w='aabaab', fontsize='small')
print(p)

