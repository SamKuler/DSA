f = open('10.in', 'w')
# 首先构造一个可以一次全消除的字符，长度为2048
loop = []
cnt = 0
for i in range(2048):
    loop.append('A' if cnt < 2 else 'B')
    cnt += 1
    if cnt >= 4:
        cnt = 0
# 在中间和开头插入B可以全消除
padding = "SEGMENTPADDING"
gn = padding+"".join(loop)
f.write(gn+'\n')
f.write('1\n')
f.write('{} B\n'.format(len(padding)+1024))
f.close()
