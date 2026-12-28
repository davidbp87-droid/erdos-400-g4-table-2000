# Erdős Problem 400 — exact g_4(n) table to n = 2000

**Status: PARTIAL finite computation. This does not solve Erdős Problem 400,
is not a complete solution, and #400 carries no prize in the sources checked,
so nothing here is prize-eligible.**

For fixed k ≥ 2, g_k(n) is the greatest excess a_1+…+a_k − n over positive
integers a_i with a_1!···a_k! dividing n!. Erdős–Graham (1980, p. 77) asked
for the typical and average size of g_k(n). For k = 2 the sharp coefficient
was claimed in 2026 work (Davis); for fixed k ≥ 3 both asymptotics remain
open. Known bounds (Li, arXiv:2606.23661, June 2026): g_k(n) ≥
(3(k−1)/ln 12 − ε) ln n for almost all n, and g_k(n) ≤ (k−1) log_2 n +
log_2 log n + O_k(1) pointwise. For k = 4 the density-one lower coefficient
is 9/ln 12 ≈ 3.622.

## Result (exact)

Complete table of g_4(n) with a witness quadruple (a ≤ b ≤ c ≤ d ≤ n,
a+b+c+d−n = g_4(n), a!b!c!d! | n!) for every 1 ≤ n ≤ 2000:
`g4_table.txt` (columns: n, g_4(n), a, b, c, d).

- Σ_{n≤2000} g_4(n) = 40370; mean 20.185; mean/ln(2000) = 2.6556.
- Summatory means: X=250: 11.980 (mean/ln X = 2.1697); X=500: 14.472 (2.3287); X=1000: 17.295 (2.5037); X=1500: 19.063 (2.6067); X=2000: 20.185 (2.6556) — still below the asymptotic density-one coefficient 3.622, as expected at this height. Median g_4(n) for 1000 < n ≤ 2000 is 23, minimum 17 there.
- Maximum in range: g_4(1552) = 28, witness (239, 383, 479, 479); g_4(2000) = 24, witness (123, 479, 479, 943).
- Records: 3 at 1, 4 at 4, 5 at 8, 6 at 9, 7 at 16, 8 at 28, 9 at 32, 10 at 36, 11 at 49, 12 at 56, 13 at 81, 15 at 128, 16 at 144, 17 at 192, 19 at 256, 20 at 512, 22 at 513, 24 at 768, 25 at 1026, 26 at 1056, 27 at 1536, 28 at 1552 (full list in `g4_2000.log`). Note the record values skip 14, 18, 21 and 23.

The first values are g_4(1..20) = 3,3,3,4,3,4,3,5,6,6,5,6,5,5,5,7,6,7,6,7.
Note g_4(n) ≥ g_3(n)+1 (append a fourth argument 1 to a g_3 witness); the
seed witnesses used for pruning are in `seed_g3_2000.txt`.

## Novelty check (2026-12-28, before computing and again before publishing)

Negative search, not a priority claim:

- OEIS: A400979/A400980 are g_2(n) and its partial sums (b-files to
  n = 10000, Manyama, Oct 2026); A400981/A400982 are g_3(n) and its partial
  sums (b-files to n = 10000). Reading those entries, their Links and
  b-files directly shows no g_4 sequence; an OEIS term search for
  3,3,3,4,3,4,3,5,6,6,5,6,5,5,5,7,6,7,6,7 returned no results.
- Erdős Problem a Day submissions on #400 found: g_2 to 10^6 (VERIFIED,
  26 Dec 2026), own g_3 to 6000 (VERIFIED, 25 Dec 2026), and analytic
  partials (Branch, DotCSV, Davis); no g_4 table located.
- Zenodo/DataCite title searches for "Erdos Problem 400" returned no
  records; teorth/erdosproblems issues on #400 are #400 (closed, unrelated)
  and #471 (linking OEIS A400979/A400981); GitHub repository search for
  erdos-400 factorial found only rolottr/erdos-400-factorial-excess-1e6
  (g_2). No exact g_4 table at any height was located.

## Method

Each a_i ≤ n (else a_i! > n! ≥ a!b!c!d!), so sort a ≤ b ≤ c ≤ d ≤ n.
Legendre's formula v_p(m!) = (m − s_p(m))/(p−1) gives: a!b!c!d! | n! iff
for every prime p, with r = a+b+c+d−n,
r ≤ s_p(a)+s_p(b)+s_p(c)+s_p(d) − s_p(n).
For n ≤ 2000 < 2^11, s_2(a_i) ≤ 11, so r ≤ 43 and the search cap 48 is safe.
`g4.c` enumerates every quadruple a ≤ b ≤ c ≤ d ≤ 2000 with
a+b+c+d ≤ 2048 (30,631,416,761 quadruples), prunes with p = 2, 3, 5 and with the
seed lower bounds g_4(n) ≥ g_3(n)+1 (valid witnesses, checked exactly by
`verify.py`; pruning only discards r that cannot beat a known witness),
then checks all primes p ≤ d. Exact integer arithmetic; no solver.
Run log: `g4_2000.log`.

## Verification (adversarial)

- `verify.py`: all 2000 witnesses checked by exact big-integer factorial
  divisibility and by Legendre prime exponents for every prime p ≤ n;
  seed g_3 witnesses checked exactly; brute-force optimality over all
  quadruples with exact factorials for n ≤ 40; 4 negative controls
  (inflated g, perturbed witness, unsorted witness, truncated table)
  all rejected.
- `g4_alt.cpp`: independent second implementation (prime-exponent
  floor-sum criterion, reverse loop order) reproduces g_4(n) for all
  n ≤ 500 exactly.
- Clean-copy run of `./run.sh 500` (rebuild, re-enumerate prefix, alt
  implementation, verify) passes; `./run.sh` re-enumerates to 2000 and
  diffs against the published table.

## Reproduce

```
./run.sh        # full table to 2000 (nice -n 10; tens of minutes under load)
./run.sh 500    # prefix check
python3 verify.py g4_table.txt
```

## Authorship and disclosure

Author: David Balsa <davidbp87@gmail.com>. Consent to publication: yes.
Computation and write-up by Muse (Meta) Spark 1.3 under David's direction;
David authorised submission and did not personally check the mathematics.
No peer review.
