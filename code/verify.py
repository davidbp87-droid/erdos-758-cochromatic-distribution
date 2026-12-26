#!/usr/bin/env python3
"""Independent check: cochromatic number by exact set-partition DP
(no bipartite/split characterisation), all labelled graphs n<=6,
compared with data/table.txt; plus negative controls."""
import itertools

def cochromatic(n, edges):
    adj = [[False]*n for _ in range(n)]
    for u, v in edges:
        adj[u][v] = adj[v][u] = True
    good = []
    for mask in range(1, 1 << n):
        vs = [i for i in range(n) if mask >> i & 1]
        clique = all(adj[a][b] for a, b in itertools.combinations(vs, 2))
        indep = all(not adj[a][b] for a, b in itertools.combinations(vs, 2))
        if clique or indep:
            good.append(mask)
    INF = 99
    dp = [INF]*(1 << n); dp[0] = 0
    for mask in range(1 << n):
        for g in good:
            if g & mask == 0:
                dp[mask | g] = min(dp[mask | g], dp[mask] + 1)
    return dp[(1 << n) - 1]

def distribution(n):
    pairs = list(itertools.combinations(range(n), 2))
    cnt = {1: 0, 2: 0, 3: 0}
    for bits in range(1 << len(pairs)):
        edges = [pairs[k] for k in range(len(pairs)) if bits >> k & 1]
        cnt[cochromatic(n, edges)] += 1
    return cnt

def main():
    table = {}
    for line in open('data/table.txt'):
        p = dict(kv.split('=') for kv in line.split())
        table[int(p['n'])] = (int(p['z1']), int(p['z2']), int(p['z3']))
    for n, row in table.items():
        assert sum(row) == 2**(n*(n-1)//2), (n, row)
    print('row sums = 2^(n choose 2) for all rows')
    for n in range(1, 6):
        d = distribution(n)
        assert (d[1], d[2], d[3]) == table[n], (n, d, table[n])
    print('partition-DP second implementation agrees for n<=5')
    # n=6: direct 2-partition search (subset + complement each clique/indep),
    # no bipartite/split characterisation; z=3 by known z(6)<=3 (declared)
    n = 6; pairs = list(itertools.combinations(range(n), 2)); cnt = {1:0,2:0,3:0}
    for bits in range(1 << len(pairs)):
        adj = [0]*n
        for k,(u,v) in enumerate(pairs):
            if bits >> k & 1: adj[u] |= 1<<v; adj[v] |= 1<<u
        def good(mask):
            vs=[i for i in range(n) if mask>>i & 1]
            return (all(adj[a]>>b & 1 for a,b in itertools.combinations(vs,2)) or
                    all(not (adj[a]>>b & 1) for a,b in itertools.combinations(vs,2)))
        full=(1<<n)-1
        if bits==0 or bits==(1<<len(pairs))-1: cnt[1]+=1
        elif any(good(m) and good(full^m) for m in range(1,full)): cnt[2]+=1
        else: cnt[3]+=1
    assert (cnt[1],cnt[2],cnt[3]) == table[6], (cnt, table[6])
    print('direct 2-partition second implementation agrees for n=6')
    # negative controls / known small graphs
    c5 = [(i, (i+1) % 5) for i in range(5)]
    assert cochromatic(5, c5) == 3
    petersen = c5 + [(i, i+5) for i in range(5)] + \
        [(5+i, 5+(i+2) % 5) for i in range(5)]
    assert cochromatic(10, petersen) == 3
    assert cochromatic(4, [(0, 1), (2, 3)]) == 2
    bad = list(table[6]); bad[2] += 1
    assert tuple(bad) != table[6] and sum(bad) != 2**15
    print('negative controls PASS')
    print('PASS')

if __name__ == '__main__':
    main()
