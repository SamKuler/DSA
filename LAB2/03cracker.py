import random

n = 500000
m = 500000
lst = "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
gn = []
f = open("03.in", "w")
for _ in range(n):
    gn += random.choice(lst)
    while (len(gn) > 1 and gn[-1] == gn[-2]):
        gn[-1] = random.choice(lst)
f.write(''.join(gn))
f.write("\n")
f.write(str(m)+"\n")
for _ in range(m):
    f.write("0"+" "+random.choice(lst))
    f.write("\n")
f.close()
