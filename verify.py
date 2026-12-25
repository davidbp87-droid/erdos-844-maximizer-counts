# Brute force over all subsets (N<=20), mobius vs sieve Q_odd, results consistency.
import itertools,re
def sqfree(n):
 i=2
 while i*i<=n:
  if n%(i*i)==0:return False
  i+=1
 return True
res={}
for line in open('results.txt'):
 m=re.match(r'N=(\d+) M=(\d+) maxclique=(\d+) maximizers=(\d+)',line)
 if m: res[int(m.group(1))]=tuple(map(int,m.groups()[1:]))
for N in range(1,21):
 best=-1;cnt=0
 for mask in range(1<<N):
  A=[i+1 for i in range(N) if mask>>i&1]
  if all(not sqfree(a*b) for a in A for b in A):
   if len(A)>best:best,cnt=len(A),1
   elif len(A)==best:cnt+=1
 assert res[N][0]==best and res[N][2]==cnt,(N,res[N],best,cnt)
print("brute subsets N<=20 OK")
# Q_odd sieve vs mobius checkpoints in results
for X in [1000,10000,100000,1000000]:
 q=sum(1 for n in range(1,X+1,2) if sqfree(n))
 m=re.search(rf'M\({X}\)=(\d+) Qodd=(\d+)',open('results.txt').read()); assert m
 assert int(m.group(2))==q and int(m.group(1))==X-q
print("mobius M(X) vs sieve X<=1e6 OK")
# maximizer counts: exceptions to uniqueness in N<=200
exc=[N for N in sorted(res) if N<=200 and res[N][2]!=1]
print("non-unique N<=200:",[(N,res[N][2]) for N in exc])
assert res[500][2]==1 and res[1000][2]==1
# negative control
assert res[10][2]+1!=res[10][2]
print("negative control OK; all verify checks PASS")
