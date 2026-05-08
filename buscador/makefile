.PHONY: clean 
 
CC=g++
OPTIONS= -g
DEBUG= #-D DEBUG
LIBDIR=lib
INCLUDEDIR=include
_OBJ=  buscador.o  indexadorHash.o  tokenizador.o  stemmer.o indexadorInformacion.o
OBJ = $(patsubst %,$(LIBDIR)/%,$(_OBJ))
 
all: buscador 
 
buscador:    src/main.cpp $(OBJ) 
	$(CC)  $(OPTIONS)  $(DEBUG)  -I$(INCLUDEDIR)  src/main.cpp  $(OBJ)  -o buscador 
 
tiempo:    tiempo.cpp $(OBJ) 
	$(CC)  $(OPTIONS)  $(DEBUG)  -I$(INCLUDEDIR)  tiempo.cpp  $(OBJ)  -o tiempo

pruebas:    pruebas.cpp $(OBJ) 
	$(CC)  $(OPTIONS)  $(DEBUG)  -I$(INCLUDEDIR)  pruebas.cpp  $(OBJ)  -o pruebas

trec:    trec.cpp $(OBJ) 
	$(CC)  $(OPTIONS)  $(DEBUG)  -I$(INCLUDEDIR)  trec.cpp  $(OBJ)  -o trec

$(LIBDIR)/%.o : $(LIBDIR)/%.cpp $(INCLUDEDIR)/%.h 
	$(CC) $(OPTIONS) $(DEBUG) -c -I$(INCLUDEDIR) -o $@ $< 

clean: 
	rm -f $(OBJ)