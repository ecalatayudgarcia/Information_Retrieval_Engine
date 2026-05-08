#include <iostream>  
#include <string> 
#include "buscador.h" 
#include "indexadorHash.h" 
 
using namespace std; 
 
int main() { 
    IndexadorHash  b("./StopWordsEspanyol.txt",  ".  ,:",  false,  false, "./indicePrueba", 0, false); 
    
    b.Indexar("./listaFicheros_corto.txt"); 
    b.GuardarIndexacion(); 
    
    Buscador a("./indicePrueba", 0); 
    cout << "Buscador: " << a; 
    cout << a.DevolverTipoStemming () << endl; 
    // Estaría accediendo al método de la clase ?IndexadorHash? de la que ?Buscador? está heredando
    a.IndexarPregunta("pal1 pal1 pal2 documentos sobre la Guerra Civil española");
    
    //a.Buscar("CorpusTime/Preguntas",  423,  1, 83);
    //cout << a;
    a.ImprimirResultadoBusqueda(20); 
    
    if(a.Buscar(20)) 
        a.ImprimirResultadoBusqueda(10, "josete.txt"); 
    
    
    if(a.CambiarFormulaSimilitud(1)){ 
        if(a.Buscar(20)) 
            a.ImprimirResultadoBusqueda(10); 
    }
    
    IndexadorHash  c("./StopWordsIngles.txt",  ".  ,:",  false,  false, "./nada", 2, false); 
    c.Indexar("listaFicheros_corto.txt");
    c.GuardarIndexacion();

    Buscador d("./nada",1);
    d.IndexarPregunta("Ibai encontrado tirado en el suelo de una gasolinera de Bigastro");
    d.Buscar();
    d.ImprimirResultadoBusqueda(12312);

    return 0;
}