#include <iostream>  
#include <string> 
#include "buscador.h" 
#include "indexadorHash.h" 
 
using namespace std; 
 
int main() {
    //HAY QUE PROBAR TMB SIN STEMMER (CAMBIAR EL 2 POR 0) 
    IndexadorHash  b("./StopWordsIngles.txt",  ".  ,:",  false,  false, "./indiceTrec", 2, false); 
    b.Indexar("ficherosTimes.txt"); 
    b.GuardarIndexacion(); 
    
    Buscador a("./indiceTrec", 1);
    a.Buscar("CorpusTime/Preguntas/",  423,  1, 83);
    a.ImprimirResultadoBusqueda(423,"fich_salida_buscador.txt");

    
    return 0;
}