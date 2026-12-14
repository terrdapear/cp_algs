import sys
#sys.setrecursionlimit(300_000)

def solve(I,O): # sol rawr
    pass

def main():
    out = []
    
    I = sys.stdin.readline
    O = out.append
    
    t = 1
    t = int(I()) # comment out if necessary
    for _ in range(t):
        solve(I,O)
        
    print("\n".join(map(str,out)))

main()

# Give up on your dreams and die - Levi Ackerman