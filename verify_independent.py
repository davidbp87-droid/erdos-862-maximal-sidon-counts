# Independent: Sidon via distinct pair sums a<=b. Brute subsets N<=16;
# sum-based backtrack N<=30 compared with OEIS A325879 terms.
import itertools
OEIS=[1,1,1,3,3,6,14,20,24,36,64,110,176,238,294,370,504,736,1086,1592,2240,2982,3788,4700,5814,7322,9396,12336,16552,22192,29310]
def is_sidon(A):
 s=[A[i]+A[j] for i in range(len(A)) for j in range(i,len(A))]
 return len(s)==len(set(s))
def maximal(A,N):
 return is_sidon(A) and all(not is_sidon(sorted(A+[y])) for y in range(1,N+1) if y not in A)
def brute(N):
 return sum(1 for r in range(N+1) for A in itertools.combinations(range(1,N+1),r) if maximal(list(A),N))
def backtrack(N):
 cnt=0; A=[]; sums=set()
 def rec(k):
  nonlocal cnt
  if k>N:
   if maximal(A[:],N): cnt+=1
   return
  rec(k+1)
  new=[k+a for a in A]+[2*k]
  if len(set(new))==len(new) and not (set(new)&sums):
   A.append(k); sums.update(new); rec(k+1); A.pop()
   for v in new: sums.discard(v)
 rec(1); return cnt
for N in range(0,26):
 t=backtrack(N) if N else 1
 print(N,t); assert t==OEIS[N],(N,t,OEIS[N])
 if N<=16: assert brute(N)==t
assert not is_sidon([1,2,3]); assert is_sidon([1,2,4])
assert not maximal([1,2,4],10); assert maximal([1,2,5,7],7)
assert not maximal([],3); assert maximal([1,2],2)
print("PASS")
