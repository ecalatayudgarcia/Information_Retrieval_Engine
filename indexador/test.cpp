#include <iostream> 
#include <string>
#include <list> 
#include "indexadorHash.h"

using namespace std;

int
main(void)
{
    IndexadorHash  b("./StopWordsEspanyol.txt",  ".  ,:",  false,  true, "./indiceTest", 0, true); 
    b.Indexar("listaFicheros.txt");
    b.GuardarIndexacion();

    IndexadorHash  c("./StopWordsEspanyol.txt",  ".  ,:",  false,  true, "./indiceTesCorto", 0, true); 
    c.Indexar("listaFicheros_corto.txt");
    c.GuardarIndexacion();

    IndexadorHash  d("./indiceTesCorto"); 
    d.BorraDoc("corpus_corto/fichero1.txt");
    d.GuardarIndexacion();

}
