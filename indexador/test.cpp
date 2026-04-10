#include <iostream> 
#include <string>
#include <list> 
#include "indexadorHash.h"

using namespace std;

int
main(void)
{
    IndexadorHash a("./StopWordsEspanyol.txt", ". ,:", true, false, "./indicePrueba", 1, true);
    
    a.IndexarPregunta("hola prueba hola ok el la si ke lo ke ke ke ke");
    a.ImprimirIndexacionPregunta();
    a.ImprimirPregunta();

    string preg = "pruebastasdtreadf";
    InformacionTerminoPregunta inf;
    
    cout << a.DevuelvePregunta(preg, inf) << "\t" << preg << "\t" << inf << endl;

    a.IndexarPregunta("segunda preguta para ver si se borra todo lo de la primera");
    a.ImprimirIndexacionPregunta();
    a.ImprimirPregunta();

    preg = "pruebastasdtreadf";
    inf;
    
    cout << a.DevuelvePregunta(preg, inf) << "\t" << preg << "\t" << inf << endl;

    InformacionPregunta inf2;
    cout << a.DevuelvePregunta(inf2) << endl;
    cout << inf2 << endl;

    IndexadorHash b("./StopWordsIngles.txt", ". ,:", true, false, "./indicePruebaIngles", 2, true);

}
