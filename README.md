# Erdős Problem #862: number of maximal Sidon subsets, N ≤ 64 (confirmation of OEIS A325879)

## Claim (finite partial advance; not a solution of #862, no prize claim)

A1(N) = number of inclusion-maximal Sidon subsets of {1,…,N} (Sidon:
all pairwise sums a+b, a ≤ b, distinct; maximal: no element of
{1,…,N} can be added). Correction (2026-12-27, after the Erdős
Problem a Day review vz66sz): OEIS A325879's b-file
(https://oeis.org/A325879/b325879.txt, by Fausto Cariboni;
downloaded and checked term by term on 2026-12-27) already runs
to n=100, so the values below are known, not new. An earlier
version wrongly stated A325879 ends at N=45 and presented
N=46..64 as an exact extension; that claim is withdrawn. The
computed values for N = 46..64 (`data.csv`), agreeing with the
b-file, are:

931034, 1128980, 1357932, 1619326, 1922978, 2272432, 2688010, 3180592, 3778828, 4500730, 5388588, 6470228, 7799756, 9399624, 11329364, 13618274, 16325024, 19466356, 23118248

In particular A1(64) = 23118248. Growth check: log2 A1(64) ≈ 24.46
≈ 3.06·√64, consistent with A1(N) = 2^{Θ(√N)}; this finite table
proves no asymptotic statement. The enumeration was stopped at N = 64
(node count 715461507; each further N costs ≈1.2× the previous).

## Prior work (declared honestly)

- #862 (Cameron–Erdős) asks whether A1(N) < 2^{o(√N)} and whether
  A1(N) > 2^{N^c}. It is resolved: Saxton–Thomason (2015) implies at
  least 2^{(1.16+o(1))√N} Sidon sets, hence A1(N) ≥ 2^{(0.16+o(1))√N}.
- Erdős Problem a Day lists #862 as "Solved (Lean)" (database updated
  2026-01-21), no reader submission shown when checked 2026-12-26;
  December 2026 Palomar/Lean formalizations of the lower bound exist.
- OEIS A325879 (maximal, distinct differences) has a b-file to
  n=100 (Fausto Cariboni); its value at N=45 is 758518, reproduced
  exactly by our code, as are all values to N=64. Not to be
  confused with
  A382395 (maximum-sized Sidon subsets, to N = 60), A143823 (all Sidon
  subsets), or A325878 (weak maximal variant, b-file to 60).

## Novelty check (2026-12-26)

Checked before computing: OEIS A325879/A382395/A143823 (incl. b-files
and Links)/A325878; erdosproblems.com/862; erdosproblemaday.com/
problem/862; Zenodo/DataCite and web search for Erdős 862 December 2026
claims; after computing, web search for the terms 931034, 1128980
(no matching table located). That search missed the A325879
b-file to n=100 (see correction above); no priority claim is made
and the values are a confirmation of known terms.

## Method and exactness

`count_maximal_sidon.c N` decides elements 1..N in increasing order,
maintaining the set of positive differences as a two-word bitmask.
Adding k is allowed iff the new differences k−a (a in the current set)
are pairwise distinct and disjoint from existing differences — exactly
the Sidon condition (distinct differences ⟺ distinct pair sums a ≤ b).
At each leaf every omitted y is tested for addability; the set is
counted iff none is addable (inclusion-maximality). Complete
enumeration, exact 64-bit integer counts; node counts in `data.csv`.
`verify_independent.py` is an independent sum-based implementation:
brute force over all subsets for N ≤ 16, backtracking for N ≤ 25,
matching OEIS A325879, with negative controls (non-Sidon [1,2,3];
[1,2,4] not maximal in N=10; [1,2,5,7] maximal in N=7).

## Reproduce

    ./run.sh
    gcc -O3 -o count count_maximal_sidon.c && nice -n 10 ./count 64

Not peer reviewed.
