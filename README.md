# Erdős problem #758 — labelled graphs by cochromatic number, n ≤ 8

Finite partial result. Not a complete solution; nothing prize-eligible.
This problem is **not untouched in substance**: the cochromatic numbers
z(n) = max over n-vertex graphs of the cochromatic number are known for
n ≤ 19, and a July 2026 unrefereed candidate computer-assisted proof
claims z(20) = 6 (Zenodo DOI 10.5281/zenodo.21647645, declared here, not
reproduced or endorsed). We do not claim z(20).

## Result
Exact distribution of **labelled** graphs on n ≤ 8 vertices by cochromatic
number z(G) (minimum partition into cliques / independent sets):

| n | total | z=1 | z=2 | z=3 |
|---|---|---|---|---|
| 1 | 1 | 1 | 0 | 0 |
| 2 | 2 | 2 | 0 | 0 |
| 3 | 8 | 2 | 6 | 0 |
| 4 | 64 | 2 | 62 | 0 |
| 5 | 1024 | 2 | 1010 | 12 |
| 6 | 32768 | 2 | 18162 | 14604 |
| 7 | 2097152 | 2 | 400554 | 1696596 |
| 8 | 268435456 | 2 | 11653154 | 256782300 |

Sanity: the 12 labelled graphs on 5 vertices with z=3 are the 12 labellings
of C5.

## Method
C enumeration of all labelled graphs (`code/count.c`, run under `nice -n 10`).
z(G)=1 iff G empty or complete (n≥2). z(G)≤2 iff G is bipartite, the
complement is bipartite, or G is a split graph (degree-sequence criterion);
otherwise z(G)=3 for n≤8. Update (2026-12-27, after the Erdős Problem a
Day review ts3t9x): the earlier version took z(8)≤3 from prior
literature as a declared dependency. That dependency is now dropped:
`code/verify_z8.c` (log `logs/verify_z8.log`) generates all 12346
unlabelled graphs on 8 vertices (counts 1,2,4,11,34,156,1044,12346
for n=1..8 as controls), computes the exact cochromatic number of
each type by set-partition DP over homogeneous subsets, and finds
maximum 3 — no 8-vertex graph needs cochromatic number 4. Weighting
by 8!/|Aut| also reproduces the labelled n=8 row above exactly.
Independent verification (`code/verify.py`, stdlib Python): exact
set-partition DP cochromatic number for all labelled graphs n≤5, direct
2-partition search for n=6, row sums, negative controls (C5 and Petersen
have z=3; corrupted table rejected). See `logs/verify.log`, `ADVERSARIAL.md`.

## Novelty check (2026-12-26)
OEIS searched by description and by values (400554, 11653154, 256782300),
including b-files/Links of returned sequences: no matching sequence located.
Zenodo/DataCite and Erdős Problem a Day December 2026 searched by problem
number/topic: no record with this distribution located (the z(20) candidate
above is neighbouring prior work). Negative searches are not a priority proof.

Reproduce: `gcc -O2 -o count code/count.c && nice -n 10 ./count` (n=8 row
takes minutes); `python3 code/verify.py`;
`gcc -O2 -o /tmp/verify_z8 code/verify_z8.c && nice -n 10 /tmp/verify_z8`.
