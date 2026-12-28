# Submission — Erdős Problem 400, exact g_4(n) table to n = 2000

Author: David Balsa <davidbp87@gmail.com>
Consent to publication: yes.
Repository: https://github.com/davidbp87-droid/erdos-400-g4-table-2000

**Outcome class: PARTIAL finite computation.** This does not solve Erdős
Problem 400, is not a complete solution, and #400 carries no prize in the
sources checked, so it is not prize-eligible.

For fixed k ≥ 2, g_k(n) is the greatest excess a_1+…+a_k − n over positive
integers a_i with a_1!···a_k! dividing n! (Erdős–Graham 1980, p. 77: typical
and average size). I submit the exact table of g_4(n) with a witness
quadruple a ≤ b ≤ c ≤ d ≤ n for every 1 ≤ n ≤ 2000 (`g4_table.txt`):
Σ_{n≤2000} g_4(n) = 40370, mean 20.185 (mean/ln 2000 = 2.6556, below the
density-one lower coefficient 9/ln 12 ≈ 3.622 of Li, arXiv:2606.23661, as
expected at this height), maximum g_4(1552) = 28 with witness
(239, 383, 479, 479), g_4(2000) = 24 with witness (123, 479, 479, 943).
Records: 13 at 81, 15 at 128, 17 at 192, 19 at 256, 20 at 512, 22 at 513,
24 at 768, 25 at 1026, 26 at 1056, 27 at 1536, 28 at 1552.

Method: each a_i ≤ n; Legendre's digit-sum criterion
r = a+b+c+d−n ≤ s_p(a)+s_p(b)+s_p(c)+s_p(d) − s_p(n) for all primes p;
exhaustive enumeration of all 30,631,416,761 quadruples a ≤ b ≤ c ≤ d ≤ 2000
with sum ≤ 2048 (cap 48 safe since s_2(a_i) ≤ 11), pruning only with
p = 2, 3, 5 and with valid seed lower bounds g_4(n) ≥ g_3(n)+1 whose
witnesses are included and checked exactly. Exact integer arithmetic.

Verification: `verify.py` checks all 2000 witnesses by exact big-integer
factorial divisibility and Legendre exponents, brute-force optimality for
n ≤ 40, and 4 negative controls (all rejected); `g4_alt.cpp`, an
independent implementation with a different criterion and loop order,
reproduces g_4(n) for n ≤ 500; clean-copy `./run.sh 500` passes.

Novelty (checked 2026-12-28 before computing and before publishing;
negative search, not a priority claim): OEIS A400979–A400982 are g_2/g_3
and their partial sums (b-files to 10000, read directly with Links); no
g_4 sequence found by OEIS term search. Erdős Problem a Day #400
submissions found are g_2 to 10^6, g_3 to 6000 and analytic partials; no
g_4 table located in Zenodo/DataCite title searches, teorth issues
(#400, #471) or GitHub repository search.

Disclosure: computation and write-up by Muse (Meta) Spark 1.3 under
David's direction. David authorised submission and did not personally
check the mathematics. No peer review.

Signed: David Balsa <davidbp87@gmail.com>
