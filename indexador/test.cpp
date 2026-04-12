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
    
    {
        IndexadorHash b("./StopWordsEspanyol.txt", ". ,:", false, false, "./indicePrueba", 0, true);

        if(b.IndexarDirectorio("./directorio_que_no_existe"))
            cout << "SE HA INDEXADO EL DIRECTORIO ./directorio_que_no_existe" << endl;
        else
            cout << "NO SE HA INDEXADO EL DIRECTORIO ./directorio_que_no_existe" << endl;

        IndexadorHash a("./StopWordsEspanyol.txt", ". ,:", false, false, "./indicePrueba", 0, true);

        //system("rm /home/tad/16-17/indexador/corpus_corto/*.tk");
        //system("rm ./corpus_corto/*.tk");
        if(a.IndexarDirectorio("./corpus_corto"))
            cout << "SE HA INDEXADO EL DIRECTORIO ./corpus_corto" << endl;
        else
            cout << "NO SE HA INDEXADO EL DIRECTORIO ./corpus_corto" << endl;

        InformacionTermino inf1;

        if(a.Devuelve("pal1", inf1))
            cout << "pal1 SE HA INDEXADO: " << inf1 << endl;
        else
            cout << "pal1 NO SE HA INDEXADO" << endl;

        if(a.Devuelve("pal7", inf1))
            cout << "pal7 SE HA INDEXADO: " << inf1 << endl;
        else
            cout << "pal7 NO SE HA INDEXADO" << endl;

        InfTermDoc infDoc1;

        if(a.Devuelve("pal1", "./corpus_corto/fichero1.txt", infDoc1))
            cout << "pal1 SE HA INDEXADO EN ./corpus_corto/fichero1.txt: " << infDoc1 << endl;
        else
            cout << "pal1 NO SE HA INDEXADO EN ./corpus_corto/fichero1.txt" << endl;

        if(a.Devuelve("pal1", "fichero1.txt", infDoc1))
            cout << "pal1 SE HA INDEXADO EN fichero1.txt: " << infDoc1 << endl;
        else
            cout << "pal1 NO SE HA INDEXADO EN fichero1.txt" << endl;

        if(a.Devuelve("pal7", "./corpus_corto/fichero1.txt", infDoc1))
            cout << "pal7 SE HA INDEXADO EN ./corpus_corto/fichero1.txt: " << infDoc1 << endl;
        else
            cout << "pal7 NO SE HA INDEXADO EN ./corpus_corto/fichero1.txt" << endl;

        if(a.Existe("pal1"))
            cout << "pal1 SE HA INDEXADO" << endl;
        else
            cout << "pal1 NO SE HA INDEXADO" << endl;

        if(a.Existe("pal7"))
            cout << "pal7 SE HA INDEXADO" << endl;
        else
            cout << "pal7 NO SE HA INDEXADO" << endl;
    }

}
