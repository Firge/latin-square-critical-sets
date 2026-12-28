"""Move the inserted matched label before the previous unmatched one."""
import sys
n=int(sys.argv[1])
p=list(range(n));p[-2],p[-3]=p[-3],p[-2]
for line in sys.stdin:
    if line.startswith('HIT '):
        s=line.split()[-1]
        assert len(s)==n*n
        print(''.join('.' if (v:=s[n*i+j])=='.' else str(p[int(v)]) for i in p for j in p))
