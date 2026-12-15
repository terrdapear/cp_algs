class FenwickTree: # indices are 0-indexed
    def __init__(s, a):
        s.a = list(a)
        s.n = len(a)
        s.T = [0] + list(a)
        for i in range(1, s.n+1):
            p = i + (i & -i)
            if p <= s.n:
                s.T[p] += s.T[i]

    def sum(s, x): # recall in a diff array, sum(x) = a[x]
    # prefix sum over a[0..x] inclusive
        x += 1
        total = 0
        while x:
            total += s.T[x]
            x -= (x & -x)
        return total
   
    def add(s, x, delta): 
    # a[x] += delta and updates tree accordingly
        s.a[x] += delta
        x += 1
        while x <= s.n:
            s.T[x] += delta
            x += (x & -x)
    
    def assign(s, x, y):
    # a[x] = y and updates tree accordingly
        delta = y - s.a[x]
        s.add(x, delta)

    def query(s, l, r): 
    # range sum over a[l..r] inclusive
        return s.sum(r) - s.sum(l-1)

    def update(s, l, r, delta): 
    # range updates a[l..r] if a is a difference array
        s.add(l, delta)
        if r + 1 < s.n:
            s.add(r+1, -delta)