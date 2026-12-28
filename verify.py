#!/usr/bin/env python3
"""Verify the exact g_4 table (Erdos Problem 400, k=4).

Checks, independently of g4.c:
 1. Table has exactly rows n=1..2000, witnesses 1<=a<=b<=c<=d<=n,
    a+b+c+d-n = g_4(n).
 2. Every witness satisfies a!b!c!d! | n! by exact big-integer factorials,
    and by Legendre prime exponents for every prime p<=n.
 3. Brute force over all quadruples with exact factorials for n<=40
    reproduces g_4(n) (optimality at small height, independent method).
 4. Negative controls: perturbed tables must be rejected.
Optimality for 41<=n<=2000 is the exhaustive enumeration in g4.c
(cross-checked to n<=500 by g4_alt.cpp, a different criterion/order).
"""
import math, sys

def primes_upto(m):
    sieve=[True]*(m+1); out=[]
    for i in range(2,m+1):
        if sieve[i]:
            out.append(i)
            for j in range(i*i,m+1,i): sieve[j]=False
    return out

def vp_fact(p,x):
    t=0
    while x:
        x//=p; t+=x
    return t

def check_rows(rows, expect_n=2000):
    assert len(rows)==expect_n, f"row count {len(rows)} != {expect_n}"
    primes=primes_upto(expect_n)
    fact=[math.factorial(i) for i in range(expect_n+1)]
    for idx,(n,g,a,b,c,d) in enumerate(rows,1):
        assert n==idx, (n,idx)
        assert 1<=a<=b<=c<=d<=n, (n,a,b,c,d)
        assert a+b+c+d-n==g, (n,g,a,b,c,d)
        assert fact[n]%(fact[a]*fact[b]*fact[c]*fact[d])==0, ("factorial",n)
        for p in primes:
            if p>n: break
            assert vp_fact(p,a)+vp_fact(p,b)+vp_fact(p,c)+vp_fact(p,d)<=vp_fact(p,n), ("legendre",n,p)
    return True

def brute40(rows):
    fact=[math.factorial(i) for i in range(41)]
    for n in range(1,41):
        best=-10**9
        for a in range(1,n+1):
            for b in range(a,n+1):
                for c in range(b,n+1):
                    fabc=fact[a]*fact[b]*fact[c]
                    for d in range(c,n+1):
                        if fact[n]%(fabc*fact[d])==0:
                            best=max(best,a+b+c+d-n)
        assert best==rows[n-1][1], (n,best,rows[n-1][1])
    return True

def negative_controls(rows):
    bad=[]
    r=[list(x) for x in rows]; r[999][1]+=1; bad.append(r)          # inflated g
    r=[list(x) for x in rows]; r[999][5]+=1; bad.append(r)          # witness sum off
    r=[list(x) for x in rows]; r[100][2],r[100][5]=r[100][5],r[100][2]; bad.append(r)  # unsorted
    bad.append([list(x) for x in rows[:-1]])                        # truncated
    for i,b in enumerate(bad):
        try:
            check_rows([tuple(x) for x in b])
        except AssertionError:
            continue
        raise SystemExit(f"negative control {i} was NOT rejected")
    return len(bad)

def main():
    path=sys.argv[1] if len(sys.argv)>1 else "g4_table.txt"
    rows=[tuple(map(int,l.split())) for l in open(path) if l.strip()]
    check_rows(rows)
    print(f"witnesses: {len(rows)}/{len(rows)} exact factorial + Legendre OK")
    # seed lower bounds used for pruning in g4.c: a!b!c! | n! exact,
    # hence (1,a,b,c) is a g_4 witness of excess g3+1 <= g_4(n).
    import os
    seed_path=os.path.join(os.path.dirname(os.path.abspath(path)),"seed_g3_2000.txt")
    if os.path.exists(seed_path):
        fact=[math.factorial(i) for i in range(2001)]
        for l in open(seed_path):
            n,g3,a,b,c=map(int,l.split())
            assert a+b+c-n==g3 and fact[n]%(fact[a]*fact[b]*fact[c])==0
            assert rows[n-1][1]>=g3+1
        print("seed g3 witnesses exact, g4>=g3+1 OK")
    brute40(rows)
    print("brute force optimality n<=40 OK")
    k=negative_controls(rows)
    print(f"negative controls: {k}/{k} rejected")
    s=sum(r[1] for r in rows); best=max(r[1] for r in rows)
    rec=[]; cur=-1
    for n,g,a,b,c,d in rows:
        if g>cur: cur=g; rec.append((g,n,(a,b,c,d)))
    print(f"sum g4(1..2000)={s} mean={s/2000:.6f} max={best}")
    print("records:", rec)
    print("ALL CHECKS PASS")

if __name__=="__main__":
    main()
