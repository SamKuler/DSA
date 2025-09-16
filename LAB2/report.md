# LAB2实验报告

---

由实现的结构进行分类。对`01.cpp~05.cpp`为一类，对`06.cpp~10.cpp`为一类。  

实现的错误类型如下
| 程序 | 错误类型            |
| ---- | ------------------- |
| 01   | Runtime Error       |
| 02   | Runtime Error       |
| 03   | Time Limit Exceeded |
| 04   | Wrong Answer        |
| 05   | Wrong Answer        |
| 06   | Wrong Answer        |
| 07   | Wrong Answer        |
| 08   | Wrong Answer        |
| 09   | Runtime Error       |
| 10   | Wrong Answer        |

---

### 朴素算法类01~05
采用`diff`可以快速得到这些代码与代码之间的不同。可以得知，`01.cpp`是最朴素的代码，其余在其基础上或多或少有些修改。下面按照顺序依次分析01~05。

##### 01
算法在处理插入位置单个颜色的消除正确。问题出在继续进行相邻珠子的消除上。在代码中，在`erase`之后，直接进行下一次`play`，并且访问的下标为`left-1`。虽然逻辑上正确，但是没有考虑到边界情况。这时就可以构造样例使得`left=0`从而导致越界访问（`at`）。
例如：
```
BB
1
0 B
```
程序消除后，`a.size()`为$0$。此时$a.at(-1)$出错。  
错误类型Runtime Error。

##### 02
采用`diff`和`01.cpp`比较可知：
```diff
diff -u -a -w -b 01.cpp 02.cpp
--- 01.cpp      2021-02-17 16:57:38.000000000 +0800
+++ 02.cpp      2021-02-17 17:01:22.000000000 +0800
@@ -16,7 +16,11 @@
     int size = right - left;
     if (size >= 3) {
         a.erase(left, size);
-        play(left - 1);
+
+        int next = left;
+        if (left - 1 >= 0) next = left - 1;
+
+        play(next);
     }
 }
```
相比`01.cpp`，此时增加了对`left`的判断，避免了在`left=0`时的越界（-1）访问。然而，若珠子完全消除完，则当下一次`play`的`rank`为0时（例如`left=next=0`，会导致`at`的访问错误。
例如：
```
BB
1
2 B
```
消除完`B`继续递归时，`a.size()`为$0$，故`a.at(0)`出错。  
错误类型为Runtime Error。

##### 03
采用`diff`和`01.cpp`比较可知：
```diff
diff -u -a -w -b 01.cpp 03.cpp
--- 01.cpp      2021-02-17 16:57:38.000000000 +0800
+++ 03.cpp      2021-02-17 16:58:22.000000000 +0800
@@ -16,7 +16,10 @@
     int size = right - left;
     if (size >= 3) {
         a.erase(left, size);
-        play(left - 1);
+
+        if (left < a.size()) {
+            play(left);
+        }
     }
 }
```
此时通过`left < a.size()`的判断保证了`a.at(rank)`的正确性。虽然从算法角度，程序能够解决问题，但是时间复杂度过高。  
插入字符串的时间复杂度为$O(n)$，因为插入字符可能需要移动插入点之后的所有字符。
查找连续相同字符时，需要从`rank`处向两侧查找。由于每次整个消除完成后保证其中没有连续字符，故向两头的查找不会超过2个长度。  
但是在连消的情况下，完成整个`play`函数的调用最坏需要查找整个字符串，因此时间复杂度为$O(n)$。  
删除一段字符的时间为$O(n)$，因为需要移动剩余字符来填补被删除的空间。  
故整体完成`play`函数删除的时间复杂度为$O(Cn)$，$C$为调用`play`的平均深度-1，也是插入一个字符后所引发的平均连消次数。  
由于有$m$次插入操作，因此总体的时间复杂度为$O(Cnm)$。  
一般来说，$C\ll n$，因此时间复杂度可记为$O(nm)$。因此构造最大情况即可，并且插入字符位置均在字符串开头。
生成样例的Python代码如下。
```py
# 构造样例时，只插入珠子。虽然没有消除的情况发生，但是在开头插入导致每次都需要O(n)的时间移动，总体耗时为O(mn)进而导致超时。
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
```
此时`03.cpp`会运行超时。  
故错误类型为Time Limit Exceeded。


##### 04
采用`diff`和`01.cpp`比较可知：
```diff
diff -u -a -w -b 01.cpp 04.cpp
--- 01.cpp      2021-02-17 16:57:38.000000000 +0800
+++ 04.cpp      2021-02-18 19:48:18.000000000 +0800
@@ -9,14 +9,16 @@
     int right = rank;
     char color = a.at(rank);

-    while (left >= 0 && a.at(left) == color) --left;
-    left += 1;
+    while (left > 0 && a.at(left) == color) --left;
     while (right < a.size() && a.at(right) == color) ++right;

     int size = right - left;
     if (size >= 3) {
         a.erase(left, size);
-        play(left - 1);
+
+        if (left >= 0 && left < a.size()) {
+            play(left);
+        }
     }
 }

@@ -28,7 +30,7 @@
     int rank; char color;
     for(int i = 0; i < m; ++i) {
         cin >> rank >> color;
-        a.insert(a.cbegin() + rank, color);
+        a.insert(a.cbegin() + min(rank, (int)a.size()), color);
         play(rank);
     }
```
`insert`部分使用`min`保证插入的位置是有效的，对于输入限定来说是多余的。
除此和`01.cpp`不同的是`left`的判定以及进入下一次连消的条件。进入连消时保证了下一次调用`play`的有效。但是，对于`left`判定有问题。在忽略`left`范围限制的前提下，算法查找得到的消除范围为$(left,right)$，因此，消除的元素起点应为`left+1`，消除的个数应为`right-left-1`。显然程序在错误的位置上进行消除并且多消除了一个元素。进而在相连珠子数为2时，程序会发生删除，并且删除的是`left`以及之后的三个。当然，在`left=0`时，若`a[0]`也为`color`，此时算法得到的消除范围与个数是正确的。
例如：
```
BAC
1
2 A
```
期望输出`BAAC`，然而程序输出`C`。  
程序处理`AA`的时，`left=0`，`right=3`，导致`size=3`，于是删除了`B`开始的三个字符。  
错误类型为Wrong Answer。

##### 05
采用`diff`和`03.cpp`比较可知：
```diff
diff -u -a -w -b 03.cpp 05.cpp
--- 03.cpp      2021-02-17 16:58:22.000000000 +0800
+++ 05.cpp      2021-02-17 17:04:47.000000000 +0800
@@ -24,7 +24,7 @@
 }

 int main() {
-    getline(cin, a);
+       cin >> a;
     int m = 0;
     cin >> m;
```
此时相较`03.cpp`的修改在输入字符串的方式上。由于输入的序列可能为空，因此当初始序列为空时，采用`cin`不会读取空行。因此当`n=0`时会导致后续的输入全部错误。
例如
```
 
1
0 B
```
期望输出为`B`，而实际输出为`1`。
程序将`1`当作了字符串，而`0`当作了m。  
故错误类型为Wrong Answer。

---

### 分块数组类06~10
06~10的实现均使用了分块数组。实现了在$O(\sqrt{n})$内的时间范围内完成寻址插入和删除。通过`diff`比较这些代码之间的差别，发现差别主要存在在`play`函数中，分块数组的实现是相同的。进而根据这一点进行分析。

##### 分块数组
代码中的具体实现为将整个字符串以$2048$为块大小（最大不超过$4096$）存进$4096$个块中，此时在分块的字符数组上进行珠子的插入以及消除。查找字符串中某一位置对应于找到分块数组的块标号以及在块中的位置。

##### 06
在`play`函数中实现插入时，通过`succ_len`来判断插入位置是否在当前块的末尾，如果不在，则通过`memmove`将块中插入位置之后的字符都往后移一位，然后在当前位置插入；如果在末尾，则直接在当前位置，也就是块的末尾插入。然而，程序中并没有检查插入后块的大小是否过大。如果块大小达到了上界`4096`，则此时插入后使用`memmove`会导致下一个块的数据被覆盖导致错误。因此可以构造样例使得块被覆盖导致错误。
生成样例的代码如下，此时没有任何消除。
```py
alphabet = "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
f = open("06.in", "w")
for i in range(0, 2048):
    f.write(alphabet[i % 26])
f.write("SEGMENTPADDING\n")
f.write("2049\n")
for i in range(0, 2049):
    f.write("0 {}\n".format(alphabet[i % 26]))
f.close()
```
初始序列中第一个块填写了`ABC...Z`的循环字符$2048$个，正是默认块的大小。随后写入`SEGMENTPADDING`作为第二个块的开头。此时不断在字符串开头插入字符，也就是在第一个块中插入。当插入到第$2049$个时，第一个块超过了最大大小，数据会覆盖到第二个块开头，因此会将`SEGMENTPADDING`中的`S`覆盖。  
故错误类型为Wrong Answer。

##### 07
使用`diff`和`06.cpp`进行比较
```diff
diff 06.cpp 07.cpp -u -w
--- 06.cpp      2021-02-17 17:27:26.000000000 +0800
+++ 07.cpp      2021-02-17 17:30:54.000000000 +0800
@@ -77,6 +77,13 @@
     alen++;
     plen[pos.first]++;
 
+       // 块过长，重组
+    if (plen[pos.first] >= plen_bound) {
+        p2a();
+        a2p();
+        pos = find(rank);
+    }
+
        // 计算需要消除的开区间 (l, r)
     Rank l = pos, r = pos;
     Rank lbound, rbound;
@@ -86,7 +93,7 @@
         while (l.first >= 0 && get(l) == ch) {
             l.second--;
             dis++;
-            while (l.second < 0 && l.first >= 0) {
+            if (l.second < 0 && l.first >= 0) {
                 l.first--;
                 if (l.first >= 0)
                     l.second += plen[l.first];
```
可以看到，在`06.cpp`的基础上，`07.cpp`增加了块过长重组的保护，保证了一个块的数据不会溢出覆盖到下一个块。下面关注`07.cpp`的消除以及连消逻辑。显然，此时`if`替换了`while`将导致跨块的消除出现问题。也就是说，当块与块中间存在空的块时，左侧只能从`pos`所在块往左侧寻找一个块，无法忽略空块一直找到左边界。因此可以设计空块左右两侧的消除。
生成代码如下：
```py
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
```
期望结果为空，然而程序输出`ZZZ`。程序将`loop`部分消除，第$0$个块中留存`Z`，第$1$个块空，第$2$个块中留存`ZZ`。因此`l`的确定停留在第$1$个块，没有继续检查，导致出错。  
错误类型为Wrong Answer。

##### 08
使用`diff`和`06.cpp`进行比较
```diff
diff 06.cpp 08.cpp -u -w -b
--- 06.cpp      2021-02-17 17:27:26.000000000 +0800
+++ 08.cpp      2021-02-17 17:39:26.000000000 +0800
@@ -77,12 +77,18 @@
     alen++;
     plen[pos.first]++;
 
+       // 块过长，重组
+    if (plen[pos.first] >= plen_bound) {
+        p2a();
+        a2p();
+        pos = find(rank);
+    }
+
        // 计算需要消除的开区间 (l, r)
     Rank l = pos, r = pos;
     Rank lbound, rbound;
        int dis = 0;
     int eliminated = 0;
-    while (1) {
         while (l.first >= 0 && get(l) == ch) {
             l.second--;
             dis++;
@@ -104,15 +110,6 @@
             eliminated += dis - 1;
             lbound = l;
             rbound = r;
-            if (l.first >= 0) {
-                ch = get(l);
-                dis = 1;
-            } else {
-                break;
-            }
-        } else {
-            break;
-        }
     }
 
        // 执行消除
```
在`06.cpp`的基础上，`08.cpp`也增加了块过长重组的保护。然而却删除了`while(1)`的循环。因为程序通过`eliminated`来计算要删除的字符个数，通过`lbound`和`rbound`来确定删除的范围。此时需要确认`lbound`，`rbound`为在连消情况下最长的消除区间。然而程序只考虑了单次消除的`lbound`和`rbound`进而出错。  
例如：
```
ABBAA
1
1 B
```
期望输出空，而程序输出`AAA`，处理完`B`的连消后没有继续考虑。  
错误类型为Wrong Answer。

##### 09
使用`diff`和`06.cpp`进行比较
```diff
diff 06.cpp 09.cpp -u -b -w
--- 06.cpp      2021-02-17 17:27:26.000000000 +0800
+++ 09.cpp      2021-02-17 17:33:30.000000000 +0800
@@ -77,6 +77,13 @@
     alen++;
     plen[pos.first]++;
 
+       // 块过长，重组
+    if (plen[pos.first] >= plen_bound) {
+        p2a();
+        a2p();
+        pos = find(rank);
+    }
+
        // 计算需要消除的开区间 (l, r)
     Rank l = pos, r = pos;
     Rank lbound, rbound;
@@ -120,13 +127,7 @@
         alen -= eliminated;
         l = lbound;
         r = rbound;
-        if (l.first == r.first) {
-            int len = plen[r.first] - r.second;
-            if (len > 0) {
-                memmove(&p[l.first][l.second + 1], &p[r.first][r.second], len);
-            }
-            plen[l.first] -= eliminated;
-        } else {
+        
             if (l.first >= 0) {
                 plen[l.first] = l.second + 1;
             }
@@ -139,7 +140,7 @@
             }
             for (int i = l.first + 1; i < r.first; i++)
                 plen[i] = 0;
-        }
+        
     }
 }
```
`09.cpp`考虑了块过长的问题，也正确处理了消除范围`lbound`和`rbound`的确定，然而执行消除的时候逻辑有问题。程序根据`lbound`和`rbound`来修改块的大小。对于`lbound`与`rbound`不在同一个块中，这么写没有问题。然而如果`lbound`与`rbound`定位在了同一个块，此时`l`先处理，那么该块的长度修改为`l.second+1`。由于`r`在后处理，而`r.second`是大于`l.second+1`的。这会导致`len`被赋值为负数。又由于`plen`数组是`size_t`类型，此时给`plen`数组元素赋值导致负向溢出为一个正很大的数。此时进行查找会出现错误；进行`p2a`会导致`memcpy`访问错误的内存出现段错误。
例如：
```
ACCD
1
2 C
```
进行消除时，`lbound={0,0}`，`rbound={0,4}`。因此在处理`r`右侧元素时，`len=-3`，`plen[0]`被赋值为了`18446744073709551613`。结束时调用`p2a`函数在`memcpy`处段错误。  
错误类型为Runtime Error。

##### 10
使用`diff`和`06.cpp`进行比较
```diff
diff 06.cpp 10.cpp -u -b -w
--- 06.cpp      2021-02-17 17:27:26.000000000 +0800
+++ 10.cpp      2021-02-17 17:34:41.000000000 +0800
@@ -77,6 +77,13 @@
     alen++;
     plen[pos.first]++;
 
+       // 块过长，重组
+    if (plen[pos.first] >= plen_bound) {
+        p2a();
+        a2p();
+        pos = find(rank);
+    }
+
        // 计算需要消除的开区间 (l, r)
     Rank l = pos, r = pos;
     Rank lbound, rbound;
@@ -137,7 +144,7 @@
                 }
                 plen[r.first] = len;
             }
-            for (int i = l.first + 1; i < r.first; i++)
+            for (int i = l.first; i < r.first; i++)
                 plen[i] = 0;
         }
     }
```
`10.cpp`考虑了块过长的问题。并且获得消除边界的逻辑是正确的。但由于处理跨块消除的时候，应当是完全包含在区间中的块进行消除，不应当包含左右边界（这是拿出来单独考虑的），因此程序在处理时错误地将`l`所在块的长度归零，相当于额外删除了这些字符，但是并没有减小字符串的长度，进而会导致`p2a`或者下一次的操作引发错误。此时构造跨块消除的样例即可。  
生成样例代码：
```py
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
```
执行到错误的`for`循环之前，`l`所在的块为$0$，`r`所在的块为$1$，此时已经正确处理了$1$块中的数据，并且$0$块的长度也缩减至了$0$块中`l`前的元素个数。执行循环后，$0$块的长度变为0，然而`alen`的大小不变。这样使得最后执行`p2a`的时候，拷贝$0$块中的内容量为$0$，接着继续拷贝$1$中的内容，但是从$0$开始（理应从`l.second+1`开始。最后输出的虽然长度正确，然而内容却部分被覆盖。  
期望输出`SEGMENTPADDINGBB`而结果为`BBGMENTPADDINGAA`，$1$的内容错误覆盖到`a`从$0$开始的内容。  
故错误类型为Wrong Answer。

---

###### PS
使用`diff`并不是认为哪个程序没有问题，而是为了在已知错误的基础上，快速找到可能的错误点。