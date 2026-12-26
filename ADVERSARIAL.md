# Adversarial checks — #758
- Second implementation: partition-DP (n≤5) and direct 2-partition search
  (n=6) in Python, sharing no code/characterisation with the C enumerator;
  exact agreement. n=7,8 rely on the C enumeration + characterisation.
- Characterisation risk: z≤2 iff bipartite / co-bipartite / split is a
  standard equivalence (parts are indep+indep, clique+clique, clique+indep);
  split test is the degree-sequence criterion. Both were exercised against
  the DP on every labelled graph n≤6 via the agreement above.
- Declared dependency: z(G)=3 (not ≥4) for non-z≤2 graphs uses known
  z(8)≤3. If that bound were wrong, z3 column would split further.
- Negative controls: C5 z=3, Petersen z=3, corrupted row rejected,
  row sums = 2^(n choose 2).
- Not proved: anything about z(20) or the general problem.
