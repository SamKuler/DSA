f = open('07.in', 'w')
# 首先构造一个可以一次全消除的字符，长度为2048
loop = []
cnt = 0
for i in range(2048):
    loop.append('A' if cnt < 2 else 'B')
    cnt += 1
    if cnt >= 4:
        cnt = 0
# 在中间和开头插入B可以全消除
# 根据loop创建空块，例如
# Z+loop[1:]+loop+loop[1:]+ZZ
gn = "Z"+''.join(loop[1:])+''.join(loop)+''.join(loop[1:])+"ZZ"
f.write(gn+'\n')
f.write('6\n')
f.write('1023 B\n')
f.write('1 B\n')
f.write('1024 B\n')
f.write('1 B\n')
f.write('1024 B\n')
f.write('1 B\n')
f.close()
