# Répertoires
BIN = bin/
SRC = src/
OBJ = obj/
TEST = test/
GOOD = good/

# Compilation
CC = gcc
CFLAGS = -Wall -Isrc -g
LDFLAGS = -lfl
EXEC = tpcc

ASM = _anonymous.asm
OBJ_FILE = test.o
ASM_EXEC = exec

# Cibles principales
all: $(BIN)$(EXEC)

$(BIN)$(EXEC): $(OBJ)lex.yy.o $(OBJ)tpcas.o $(OBJ)tree.o $(OBJ)symbols.o $(OBJ)utils.o $(OBJ)verif_sem.o 
	$(CC) -o $@ $^ $(LDFLAGS)

# Générer lex.yy.c dans bin/
$(OBJ)lex.yy.c: $(SRC)tpc.lex $(OBJ)tpcas.h $(SRC)tree.h $(SRC)symbols.h
	flex -o $@ $<

# Générer lex.yy.o dans bin/
$(OBJ)lex.yy.o: $(OBJ)lex.yy.c $(SRC)tree.h $(SRC)symbols.h
	$(CC) -o $@ -c $< $(CFLAGS)

# Générer tpcas.c et tpcas.h dans bin/
$(OBJ)tpcas.c $(OBJ)tpcas.h: $(SRC)tpcas.y $(SRC)tree.h $(SRC)symbols.h
	bison -d -o $(OBJ)tpcas.c $<

$(OBJ)tpcas.o: $(OBJ)tpcas.c $(OBJ)tpcas.h $(SRC)tree.h $(SRC)symbols.h
	$(CC) -o $@ -c $< $(CFLAGS)

$(OBJ)tree.o: $(SRC)tree.c $(SRC)tree.h
	$(CC) -o $@ -c $< $(CFLAGS)

$(OBJ)symbols.o: $(SRC)symbols.c $(SRC)symbols.h
	$(CC) -o $@ -c $< $(CFLAGS)

$(OBJ)utils.o: $(SRC)utils.c $(SRC)utils.h $(SRC)symbols.h $(SRC)tree.h
	$(CC) -o $@ -c $< $(CFLAGS)

$(OBJ)verif_sem.o: $(SRC)verif_sem.c $(SRC)verif_sem.h $(SRC)symbols.h $(SRC)tree.h
	$(CC) -o $@ -c $< $(CFLAGS)

# Nettoyage
clean:
	rm -f $(OBJ)*.h $(OBJ)*.c $(OBJ)*.o $(BIN)$(EXEC) $(ASM) $(ASM_EXEC) $(OBJ_FILE)
