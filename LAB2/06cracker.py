alphabet = "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
f = open("06.in", "w")
for i in range(0, 2048):
    f.write(alphabet[i % 26])
f.write("SEGMENTPADDING\n")
f.write("2049\n")
for i in range(0, 2049):
    f.write("0 {}\n".format(alphabet[i % 26]))
f.close()
