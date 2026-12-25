# Erdős Problem #844 — exact maximum size table and maximizer counts

Finite partial result only. Problem #844 (Erdős–Sárközy) asks whether, for
A subset of {1,...,N} with ab never squarefree (a=b allowed), the maximum
|A| is attained by the evens together with the odd non-squarefree numbers.
This is proved (Weisenberg, via Chvátal 1974; independently
Alexeev–Mixon–Sawin). No new proof, no complete solution claim, no prize.

## Result
Write M(N) for the maximum. Since a maximal family contains every
non-squarefree number and the squarefree part is an intersecting family
maximised by the even squarefree numbers, M(N)=N-Q_odd(N) where Q_odd(N)
counts odd squarefree integers <=N. Exact values (results.txt):
M(10^6)=594714, M(10^9)=594715253, M(10^12)=594715265318, with checkpoints
10^3..10^12 by Möbius inversion over odd k.
Number of maximizers, counted exactly as maximum cliques in the
squarefree compatibility graph (branch-and-bound with greedy-colouring
bound, main.c): unique for every N<=200 except N=3,4,6,7,8,9 (2 each),
N=5 (3), and N=21 (2); also unique at N=500, 999, 1000. In particular the
extremal family is unique for 22<=N<=200 and at the three larger points
checked; no claim is made for all N.

## Novelty check (2026-12-26, before computing)
OEIS A401886 (listed for #844 in the community database) was not located in
web search, so its b-file/Links could not be read; this is declared rather
than claimed as checked. Erdős Problem a Day lists no reader submission for
#844; web/Zenodo/DataCite searches located no December-2026 claim. A
14 Dec 2026 OpenAgentSwarms Lean starter (optimality for N<=10, attainment
for all N) is declared prior work. Dated search, not a priority proof.

## Verification
`./run.sh` recompiles, recomputes under nice -n 10, and runs verify.py:
brute force over all subsets N<=20 (maximum and maximizer count), Möbius
M(X) against direct sieve X<=10^6, non-uniqueness list, negative control.
Adversarial note: the clique counter uses the proved target size (even
squarefree count) and counts cliques of that size; the colouring bound is
the standard greedy bound, cross-checked against brute force at small N.
