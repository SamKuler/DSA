FILES = avl.h basic_tree.h rbtree.h splay.h main.cpp Makefile datagen.cpp tester.cpp results.csv report.md
HANDIN = avl.h basic_tree.h rbtree.h splay.h main.cpp

all: main BBST.tar datagen tester handin.tar

BBST.tar: $(FILES)
	tar -czf BBST.tar $(FILES)

handin.tar: $(HANDIN)
	tar -czf handin.tar $(HANDIN)

main: main.cpp avl.h basic_tree.h rbtree.h splay.h
	g++ -g -Wall -o main main.cpp

datagen: datagen.cpp
	g++ -g -Wall -o datagen datagen.cpp

tester: tester.cpp
	g++ -g -Wall -o tester tester.cpp

clean:
	rm -f main datagen tester BBST.tar handin.tar
	rm -f ./datasets/*
	rm -f ./*.tmp