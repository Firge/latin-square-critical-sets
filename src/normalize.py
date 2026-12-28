"""Move one omitted row, column and symbol to the last position in each class."""
import sys
def canonical_lines(s):
    if len(s)!=81 or set(s)-set('012345678.'): raise ValueError('bad input')
    clues=[(i//9,i%9,int(z)) for i,z in enumerate(s) if z!='.']
    perm=[]
    for p in range(3):
        v=sorted(set(range(9))-{a[p] for a in clues})
        if not v:raise ValueError('no blank line')
        b=list(range(9));b[v[0]],b[-1]=8,v[0]
        perm.append(b)
    out=['.']*81
    for i,j,z in clues:
        out[9*perm[0][i]+perm[1][j]]=str(perm[2][z])
    return ''.join(out)
if __name__=='__main__':print(canonical_lines(''.join(sys.stdin.read().split())))
