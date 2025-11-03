# You can override these on the command line:
# macOS example with Homebrew bison:  make BISON=/opt/homebrew/opt/bison/bin/bison
# Windows (Chocolatey winflexbison3): make FLEX=win_flex BISON=win_bison
FLEX ?= flex
BISON ?= bison
CC ?= gcc
CFLAGS ?= -O2 -Wall

all: minilang

minilang: minilang.tab.c lex.yy.c ast.o
	$(CC) $(CFLAGS) -o $@ minilang.tab.c lex.yy.c ast.o

minilang.tab.c minilang.tab.h: minilang.y ast.h
	$(BISON) -d minilang.y

lex.yy.c: minilang.l minilang.tab.h
	$(FLEX) minilang.l

ast.o: ast.c ast.h
	$(CC) $(CFLAGS) -c ast.c

clean:
	rm -f minilang lex.yy.c minilang.tab.* *.o
