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
}
