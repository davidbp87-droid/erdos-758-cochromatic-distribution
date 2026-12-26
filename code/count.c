/* Exact distribution of labelled graphs on n<=8 vertices by cochromatic
   number z(G). z(G)=1 iff G empty or complete (n>=2).
   z(G)<=2 iff G bipartite, complement bipartite, or G split
   (two independent parts / two clique parts / clique+independent).
   Otherwise z(G)=3 for n<=8, using the known bound z(8)<=3 (declared). */
#include <stdio.h>
#include <stdint.h>
#include <string.h>
int n;
int bipartite(uint32_t adj[8]) {
  int col[8]; for (int i = 0; i < n; i++) col[i] = -1;
  for (int s = 0; s < n; s++) if (col[s] < 0) {
    col[s] = 0; int q[8], qh = 0, qt = 0; q[qt++] = s;
    while (qh < qt) { int u = q[qh++];
      for (int v = 0; v < n; v++) if (adj[u] >> v & 1) {
        if (col[v] < 0) { col[v] = col[u]^1; q[qt++] = v; }
        else if (col[v] == col[u]) return 0; } }
  }
  return 1;
}
int split_graph(int deg[8]) {
  int d[8]; memcpy(d, deg, sizeof d);
  for (int i = 0; i < n; i++) for (int j = i+1; j < n; j++)
    if (d[j] > d[i]) { int t = d[i]; d[i] = d[j]; d[j] = t; }
  int m = 0; for (int i = 1; i <= n; i++) if (d[i-1] >= i-1) m = i;
  long lhs = 0, rhs = (long)m*(m-1);
  for (int i = 0; i < m; i++) lhs += d[i];
  for (int i = m; i < n; i++) rhs += d[i];
  return lhs == rhs;
}
int main(void) {
  for (n = 1; n <= 8; n++) {
    int pairs[28][2], m = 0;
    for (int i = 0; i < n; i++) for (int j = i+1; j < n; j++) {
      pairs[m][0] = i; pairs[m][1] = j; m++; }
    long long cnt[5] = {0};
    uint64_t total = 1ULL << m;
    for (uint64_t g = 0; g < total; g++) {
      if (n == 1 || g == 0 || g == total-1) { cnt[1]++; continue; }
      uint32_t adj[8] = {0}, cadj[8] = {0}; int deg[8] = {0};
      for (int k = 0; k < m; k++) { int u = pairs[k][0], v = pairs[k][1];
        if (g >> k & 1) { adj[u] |= 1u<<v; adj[v] |= 1u<<u; deg[u]++; deg[v]++; }
        else { cadj[u] |= 1u<<v; cadj[v] |= 1u<<u; } }
      int z2 = bipartite(adj) || bipartite(cadj) || split_graph(deg);
      cnt[z2 ? 2 : 3]++;
    }
    printf("n=%d total=%llu z1=%lld z2=%lld z3=%lld\n", n,
           (unsigned long long)total, cnt[1], cnt[2], cnt[3]);
    fflush(stdout);
  }
  return 0;
}
