all: parser

parser: parser.y minic.l ast.c codegen.c
	bison -d parser.y
	flex minic.l
	gcc -o minic_compiler parser.tab.c lex.yy.c ast.c codegen.c -w

clean:
	rm -f parser.tab.c parser.tab.h lex.yy.c minic_compiler