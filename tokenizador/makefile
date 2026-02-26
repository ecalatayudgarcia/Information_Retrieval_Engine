.PHONY: clean
CC=g++
OPTIONS=-g 
DEBUG= #-D DEBUG
LIBDIR=lib
INCLUDEDIR=include
_OBJ= tokenizador.o
OBJ= $(patsubst %,$(LIBDIR)/%,$(_OBJ))

all: practica1

practica1: src/main.cpp $(OBJ)
	$(CC) $(OPTIONS) $(DEBUG) -I$(INCLUDEDIR) src/main.cpp $(OBJ) -o practica1


prueba:
	$(CC) $(OPTIONS) $(DEBUG) -I$(INCLUDEDIR) src/prueba.cpp $(OBJ) -o prueba

tiempo: 
	$(CC) $(OPTIONS) $(DEBUG) -I$(INCLUDEDIR) main.cpp $(OBJ) -o tiempo

$(LIBDIR)/%.o : $(LIBDIR)/%.cpp $(INCLUDEDIR)/%.h
	$(CC) $(OPTIONS) $(DEBUG) -c -I$(INCLUDEDIR) -o $@ $<
	
clean:
	rm -f $(OBJ)