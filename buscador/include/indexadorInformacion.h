#pragma once

#include <list>
#include <ostream>
#include <unordered_map>
#include <ctime>
#include <vector>
using namespace std;

/*
    Para el documento X y un termino T sabremos la cardinalidad de T en el documento y las posiciones de T
*/
class InfTermDoc { //representa lo que ocurre con una palabra en concreto dentro de un UNICO documento
    friend class Buscador;
    friend ostream& operator<<(ostream& s, const InfTermDoc& p);
public:
    InfTermDoc (const InfTermDoc &);
    InfTermDoc ();		// Inicializa ft = 0
    ~InfTermDoc ();		// Pone ft = 0 
    InfTermDoc & operator= (const InfTermDoc &);
    void incFt();
    void insertPos(const int pos);
    int getFt() const;
    vector<int> getPosTerm() const;
    void setFt(int ft);
    // Añadir cuantos métodos se consideren necesarios para manejar la parte privada de la clase
private:
    string nomDoc;
    int ft;	// Frecuencia del término en el documento
    vector<int> posTerm;	
    // Solo se almacenará esta información si el campo privado del indexador almacenarPosTerm == true
    // Lista de números de palabra en los que aparece el término en el documento. Los números de palabra comenzarán desde cero (la primera palabra del documento). 
    // Se numerarán las palabras de parada. Estará ordenada de menor a mayor posición. 
};

/*
    Informacion global de un termino T en toda la coleccion de documentos
    podremos saber la frecuencia total (cuantas veces aparece en todos los docuemntos) y su informacion para cada documento con un hashtable
*/
class InformacionTermino { 
    friend ostream& operator<<(ostream& s, const InformacionTermino& p);
    friend class Buscador;
public:
    InformacionTermino (const InformacionTermino &);
    InformacionTermino ();		// Inicializa ftc = 0
    ~InformacionTermino ();		// Pone ftc = 0 y vacía l_docs
    InformacionTermino & operator= (const InformacionTermino &);
    bool apareceEnDoc(const int) const;
    void incFtc();
    void indexarEnDoc(const int,InfTermDoc&);
    InfTermDoc& obtenerInfTermDoc(const int);
    void borrarDoc(int);
    int getFtc();
    void guardarEnFichero(ofstream& f, bool almacenarPosTerm) const;
    void recuperarDeFichero(ifstream& f,bool almacenarPosTerm);
    // Añadir cuantos métodos se consideren necesarios para manejar la parte privada de la clase
private:
    int ftc;	// Frecuencia total del término en la colección
    unordered_map<int, InfTermDoc> l_docs; 
    // Tabla Hash que se accederá por el id del documento, devolviendo un objeto de la clase InfTermDoc que contiene toda la 
    //información de aparición del término en el documento
    int cache_idDoc = -1;
    InfTermDoc* cache_infTermDoc = nullptr;
};

/*
    metadatos de un documento en concreto
*/
class InfDoc {
    friend class Buscador; 
    friend ostream& operator<<(ostream& s, const InfDoc& p);
public:
    InfDoc (const InfDoc &);
    InfDoc ();	
    ~InfDoc ();
    InfDoc & operator= (const InfDoc &);
    int getId() const;
    void setId( int id);
    void incNumPal();
    void incNumPalSinParada();
    void incNumPalDiferentes();
    void setTamBytes(const int nbytes);
    void setModTime(const time_t time);
    int getNumPal() const;
    int getNumPalSinParada() const;
    int getTamBytes() const;
    int getNumPalDiferentes() const;
    time_t getFechaModificacion() const;
    void setEstadisticas(int pal, int palSin, int palDif) { this->numPal = pal; this->numPalSinParada = palSin; this->numPalDiferentes = palDif; }
    // Añadir cuantos métodos se consideren necesarios para manejar la parte privada de la clase
private:
    int idDoc;	
    // Identificador del documento. El primer documento indexado en la colección será el identificador 1
    int numPal;	// Nº total de palabras del documento
    int numPalSinParada;	// Nº total de palabras sin stop-words del documento
    int numPalDiferentes;	
    // Nº total de palabras diferentes que no sean stop-words (sin acumular la frecuencia de cada una de ellas)
    int tamBytes;	// Tamaño en bytes del documento
    time_t fechaModificacion;
    // Atributo correspondiente a la fecha y hora (completa) de modificación del documento. El tipo "Fecha/hora" lo elegirá/implementará el alumno
};



class InfColeccionDocs { 
    friend ostream& operator<<(ostream& s, const InfColeccionDocs& p);
    friend class Buscador;
public:
    InfColeccionDocs (const InfColeccionDocs &);
    InfColeccionDocs ();
    ~InfColeccionDocs ();
    InfColeccionDocs & operator= (const InfColeccionDocs &);
    void incNumDocs();
    void incNumTotalPal();
    void incNumTotalPalSinParada();
    void incNumTotalPalDiferentes();
    void incTamBytes(int t);
    void decNumDocs();
    void decNumTotalPal(int n);
    void decNumTotalPalSinParada(int n);
    void decNumTotalPalDiferentes();
    void decTamBytes(int t);
    int getNumDocs() const;
    int getNumTotalPal() const;
    int getNumTotalPalSinParada() const;
    int getNumTotalPalDiferentes() const;
    int getTamBytes() const;
    void setValores(int d, int pt, int pts, int pd, int tBytes) { this->numDocs = d; this->numTotalPal = pt; this->numTotalPalSinParada = pts; this->numTotalPalDiferentes = pd; this->tamBytes = tBytes; }
    // Añadir cuantos métodos se consideren necesarios para manejar la parte privada de la clase
private:
    int numDocs;	// Nº total de documentos en la colección
    int numTotalPal;	
    // Nº total de palabras en la colección 
    int numTotalPalSinParada;
    // Nº total de palabras sin stop-words en la colección 
    int numTotalPalDiferentes;	
    // Nº total de palabras diferentes en la colección que no sean stop-words (sin acumular la frecuencia de cada una de ellas)
    int tamBytes;	// Tamaño total en bytes de la colección
 
};



class InformacionTerminoPregunta { 
    friend ostream& operator<<(ostream& s, const InformacionTerminoPregunta& p);
    friend class Buscador;
public:
    InformacionTerminoPregunta (const InformacionTerminoPregunta &);
    InformacionTerminoPregunta ();
    ~InformacionTerminoPregunta ();
    InformacionTerminoPregunta & operator= (const InformacionTerminoPregunta &);
    void incFt();
    void insertarPos(int);
    void guardarEnFichero(ofstream& f, bool almacenarPosTerm) const;
    void recuperarDeFichero(ifstream& f, bool almacenarPosTerm);
    // Añadir cuantos métodos se consideren necesarios para manejar la parte privada de la clase
private:
    int ft;	// Frecuencia total del término en la pregunta
    vector<int> posTerm;	
    // Solo se almacenará esta información si el campo privado del indexador almacenarPosTerm == true
    // Lista de números de palabra en los que aparece el término en la pregunta. Los números de palabra comenzarán desde cero (la primera palabra de la pregunta). Se numerarán las palabras de parada. Estará ordenada de menor a mayor posición.
};



class InformacionPregunta { 
    friend ostream& operator<<(ostream& s, const InformacionPregunta& p);
    friend class Buscador;
public:
    InformacionPregunta (const InformacionPregunta &);
    InformacionPregunta ();	
    ~InformacionPregunta ();
    InformacionPregunta & operator= (const InformacionPregunta &);
    void reset();
    void incNumTotalPal();
    void incNumTotalPalSinParada();
    void incNumTotalPalDiferentes();
    int getNumTotalPal() const;
    int getNumTotalPalSinParada() const;
    int getNumTotalPalDiferentes() const;
    void setValores(int pTot, int pSin, int pDif) { this->numTotalPal = pTot; this->numTotalPalSinParada = pSin; this->numTotalPalDiferentes = pDif; }
    // Añadir cuantos métodos se consideren necesarios para manejar la parte privada de la clase
private:
    int numTotalPal;	
    // Nº total de palabras en la pregunta
    int numTotalPalSinParada;
    // Nº total de palabras sin stop-words en la pregunta
    int numTotalPalDiferentes;	
    // Nº total de palabras diferentes en la pregunta que no sean stop-words (sin acumular la frecuencia de cada una de ellas)
};
