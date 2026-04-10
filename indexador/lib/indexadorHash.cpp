#include "indexadorHash.h"
#include "stemmer.h"
#include <fstream>
#include <sys/stat.h>

IndexadorHash::IndexadorHash(const string& fichStopWords, const string& delimitadores, const bool& detectComp, const bool& minuscSinAcentos, 
    const string& dirIndice, const int& tStemmer, const bool& almPosTerm)
    : ficheroStopWords(fichStopWords), 
      tok(delimitadores, detectComp, minuscSinAcentos),
      directorioIndice(dirIndice), 
      tipoStemmer(tStemmer), 
      almacenarPosTerm(almPosTerm)
    {
    cargarStopWords(ficheroStopWords);
}

//TO-DO
IndexadorHash::IndexadorHash(const string& directorioIndexacion){
    //TODO
}

IndexadorHash::IndexadorHash(const IndexadorHash& otro){
    this->indice = otro.indice;	 
    this->indiceDocs = otro.indiceDocs;	 
    this->informacionColeccionDocs = otro.informacionColeccionDocs;	
    this->pregunta = otro.pregunta;
    this->indicePregunta = otro.indicePregunta;	 
    this->infPregunta = otro.infPregunta;	
    this->stopWords = otro.stopWords;
    cargarStopWords(ficheroStopWords);
    this->ficheroStopWords = otro.ficheroStopWords;
    this->tok = otro.tok;	
    this->directorioIndice = otro.directorioIndice;
    this->tipoStemmer = otro.tipoStemmer;
    this->almacenarPosTerm = otro.almacenarPosTerm;
}

IndexadorHash::~IndexadorHash(){

}

IndexadorHash& IndexadorHash::operator= (const IndexadorHash& otro){
    if(this != &otro){
        this->indice = otro.indice;	 
        this->indiceDocs = otro.indiceDocs;	 
        this->informacionColeccionDocs = otro.informacionColeccionDocs;	
        this->pregunta = otro.pregunta;
        this->indicePregunta = otro.indicePregunta;	 
        this->infPregunta = otro.infPregunta;	
        this->stopWords = otro.stopWords;
        cargarStopWords(ficheroStopWords);
        this->ficheroStopWords = otro.ficheroStopWords;
        this->tok = otro.tok;	
        this->directorioIndice = otro.directorioIndice;
        this->tipoStemmer = otro.tipoStemmer;
        this->almacenarPosTerm = otro.almacenarPosTerm;
    } 
    return *this;
}

//TO-DO
bool IndexadorHash::Indexar(const string& ficheroDocumentos){
    // Devuelve true si consigue crear el índice para la colección de documentos detallada en ficheroDocumentos, el cual contendrá un nombre de 
    // documento por línea. Los añadirá a los ya existentes anteriormente en el índice.
    // Devuelve falso si no finaliza la indexación (p.ej. por falta de memoria), mostrando el mensaje de error correspondiente, indicando el documento y 
    // término en el que se ha quedado, dejando en memoria lo que se haya indexado hasta ese momento.
    // En el caso que aparezcan documentos repetidos, documentos que no existen o que ya estuviesen previamente indexados 
    // (ha de coincidir el nombre del documento y el directorio en que se encuentre), se devolverá true, mostrando el mensaje de excepción correspondiente, 
    // y se re-indexarán (borrar el documento previamente indexado e indexar el nuevo) en caso que la fecha de modificación del documento sea más reciente 
    // que la almacenada previamente (class "InfDoc" campo "fechaModificacion"). Los casos de reindexación mantendrán el mismo idDoc.
    ifstream input;
    input.open(ficheroDocumentos.c_str());
    string archivo;
    struct stat dir;
    int err=stat(ficheroDocumentos.c_str(), &dir);
    bool todos = true;
    bool resultado = false;
    if (!input){
        cerr << "ERROR: fallo al abrir el archivo: " << ficheroDocumentos << endl;
        return false;
    }else{
        while(!input.eof()){
            archivo = "";
            getline(input,archivo);

            if(archivo.length() == 0){
                continue;
            }
            
            // SEGUNDO: hacer stat() y verificar el resultado
            err = stat(archivo.c_str(), &dir);
            
            // TERCERO: solo usar dir.st_mode si stat() tuvo ï¿½xito
            if(err != 0){
                cerr << "ERROR: No existe el archivo: " << archivo << endl;
                todos = false;
            }
            else if(S_ISDIR(dir.st_mode)){
                cerr << "ERROR: Es un directorio: " << archivo << endl;
                todos = false;
            }
            else{ //////INDEXACION DEL DOCUMENTO///////

                resultado = IndexarDoc(archivo);
                if(!resultado){
                    todos = false;
                }
            }
        }
    }

    return true;
}

bool IndexadorHash::IndexarDoc(const string& doc){
    ifstream i; 
    string linea; 
    list<string> tokens; 
    InfDoc infDoc;
    
    
    stemmerPorter st;
    int posicion = 0;
    
    i.open(doc.c_str());
    char buf_in[65536], buf_out[65536];
    i.rdbuf()->pubsetbuf(buf_in, 65536);

    if(!i){ 
        cerr << "ERROR: No existe el archivo: " << doc << endl; 
        return false; 
    } 
    else{

        auto it = this->indiceDocs.find(doc);
        if(it == this->indiceDocs.end()){ //si este documento no estaba en la coleccion
            infDoc.setId(this->indiceDocs.size() + 1);
            this->informacionColeccionDocs.incNumDocs();
            //cout << "El documento: " << doc << " tiene el id: " << infDoc.getId() << endl;
            this->indiceDocs[doc] = infDoc;
        }
        int idDoc = this->indiceDocs[doc].getId();

        while(getline(i, linea)){ 
            if(linea.length()!=0){ 
                this->tok.Tokenizar(linea,tokens);
                for(string& token : tokens){
                    //para cada token de la linea aumentar el total de palabras de este documento y de todos
                    this->informacionColeccionDocs.incNumTotalPal();
                    this->indiceDocs[doc].incNumPal();
                    
                    if(this->tipoStemmer > 0){ //pasar por el stemer
                        st.stemmer(token,this->tipoStemmer);
                    }

                    if(this->stopWords.count(token)){
                        posicion++; //si es stopword, hasta aqui
                        continue;
                    }

                    this->informacionColeccionDocs.incNumTotalPalSinParada();
                    this->indiceDocs[doc].incNumPalSinParada();
                    
                    if(this->indice.count(token) == 0){
                        this->informacionColeccionDocs.incNumTotalPalDiferentes();
                    }

                    InformacionTermino& infoTerm = this->indice[token];
                    infoTerm.incFtc();

                    InfTermDoc& infoEnDoc = infoTerm.obtenerInfTermDoc(idDoc);

                    if(infoEnDoc.getFt() == 0){
                        this->indiceDocs[doc].incNumPalDiferentes();
                    }

                    infoEnDoc.incFt();
                    if(this->almacenarPosTerm){
                        infoEnDoc.insertPos(posicion);
                    }

                    posicion++;
                }
            } 
        }

    }
      
    i.close();

    return true; 
}

//TO-DO
bool IndexadorHash::IndexarDirectorio(const string& dirAIndexar){return true;}

//TO-DO
bool IndexadorHash::GuardarIndexacion() const{return true;}

//TO-DO
bool IndexadorHash::RecuperarIndexacion (const string& directorioIndexacion){return true;}

bool IndexadorHash::IndexarPregunta(const string& preg){
    if(preg.empty()){return false;}
    // Devuelve true si consigue crear el índice para la pregunta "preg". Antes de realizar la indexación vaciará los campos privados indicePregunta e infPregunta
    // Generará la misma información que en la indexación de documentos, pero dejándola toda accesible en memoria principal (mediante las variables privadas 
    //"pregunta, indicePregunta, infPregunta")
    // Devuelve falso si no finaliza la operación (p.ej. por falta de memoria o bien si la pregunta no contiene ningún término con contenido), 
    //mostrando el mensaje de error correspondiente
    
    //indicePregunta e infPregunta
    //unordered_map<string, InformacionTerminoPregunta> indicePregunta;	//int ft; //list<int> posTerm; 
    //InformacionPregunta infPregunta; //int numTotalPal;	//int numTotalPalSinParada; //int numTotalPalDiferentes;
    this->VaciarIndicePreg();
    this->pregunta = preg;

    stemmerPorter stemmer;
    list<string> tokens;
    int posicion = 0;

    tok.Tokenizar(preg, tokens);

    if(tokens.empty()){
        return false;
    }

    for(string& token : tokens){
        this->infPregunta.incNumTotalPal();
        
        if(this->tipoStemmer > 0){
            stemmer.stemmer(token,this->tipoStemmer);
        }

        if(this->stopWords.count(token) > 0){ //es palabra de parada
            posicion++;
            continue;
        }

        this->infPregunta.incNumTotalPalSinParada();


        auto it = this->indicePregunta.find(token);

        if(it != this->indicePregunta.end()){ //si no es la primera vez q aparece el termino
            it->second.incFt();
            if(this->almacenarPosTerm){
                it->second.insertarPos(posicion);
            }
        }else{ //es la primera vez q aparece en la pregunta
            InformacionTerminoPregunta inf;
            inf.incFt();
            if(this->almacenarPosTerm){
                inf.insertarPos(posicion);
            }
            this->indicePregunta[token] = inf;
            this->infPregunta.incNumTotalPalDiferentes();
        }
        posicion++;   
    }
    return true;
}


bool IndexadorHash::cargarStopWords(const string& fichero){
    ifstream archivo(fichero);
    string palabra;
    this->stopWords.clear();
    if(!archivo.is_open()){
        return false;
    }
    stemmerPorter stemmer;
    list<string> tokens; //para pasar las palabras a minusculas sin acentos
    while(getline(archivo,palabra)){
        this->tok.Tokenizar(palabra,tokens);
        string& tok = tokens.front();
        if(this->tipoStemmer > 0){
            stemmer.stemmer(tok,this->tipoStemmer);
        }
        this->stopWords.insert(tok);
    }
    archivo.close();
    return true;
}

bool IndexadorHash::DevuelvePregunta(string& preg) const{
    // Devuelve true si hay una pregunta indexada (con al menos un término que no sea palabra de parada, o sea, que haya algún término indexado en 
    //indicePregunta), devolviéndo "pregunta" en "preg"
    if(indicePregunta.empty()){
        return false;
    }
    preg = pregunta;
    return true;
}
    
bool IndexadorHash::DevuelvePregunta(const string& word, InformacionTerminoPregunta& inf) const{
    // Devuelve true si word (aplicándole el tratamiento de stemming y mayúsculas correspondiente) está indexado en la pregunta, 
    //devolviendo su información almacenada "inf". En caso que no esté, devolvería "inf" vacío
    string wordTratada = word;
    if(this->tok.PasarAminuscSinAcentos()){
        list<string> tokenizada;
        tok.Tokenizar(word,tokenizada);
        wordTratada = tokenizada.front();
    }
    if(this->tipoStemmer > 0){
        stemmerPorter st;
        st.stemmer(wordTratada,this->tipoStemmer);
    }
    auto it = this->indicePregunta.find(wordTratada);
    if(it == this->indicePregunta.end()){
        return false;
    }

    inf = it->second;
    return true;
}
   
bool IndexadorHash::DevuelvePregunta(InformacionPregunta& inf) const{
    // Devuelve true si hay una pregunta indexada, devolviendo su información almacenada (campo privado "infPregunta") en "inf". 
    //En caso que no esté, devolvería "inf" vacío
    if(pregunta.empty()){
        return false;
    }
    inf = this->infPregunta;

    return true;
}


//TO-DO
bool IndexadorHash::Devuelve(const string& word, InformacionTermino& inf) const{return true;} 

//TO-DO
bool IndexadorHash::Devuelve(const string& word, const string& nomDoc, InfTermDoc& InfDoc) const{return true;}  

//TO-DO
bool IndexadorHash::Existe(const string& word) const{return true;}	 

//TO-DO
bool IndexadorHash::BorraDoc(const string& nomDoc){return true;} 


void IndexadorHash::VaciarIndiceDocs(){
    // Borra todos los términos del índice de documentos: toda la indexación de documentos.
    this->indiceDocs.clear();
} 

void IndexadorHash::VaciarIndicePreg(){
    // Borra todos los términos del índice de la pregunta: toda la indexación de la pregunta actual.
    this->indicePregunta.clear();
    this->infPregunta.reset();
} 

int IndexadorHash::NumPalIndexadas() const{
    return this->indice.size();
} 

string IndexadorHash::DevolverFichPalParada () const{
    return this->ficheroStopWords;
} 


void IndexadorHash::ListarPalParada() const{
    for(const string& pal : this->stopWords){
        cout << pal << endl;
    }
} 


int IndexadorHash::NumPalParada() const{
    return this->stopWords.size();
} 


string IndexadorHash::DevolverDelimitadores () const{
    return this->tok.DelimitadoresPalabra();
    // Devuelve los delimitadores utilizados por el tokenizador
}


bool IndexadorHash::DevolverCasosEspeciales () const{
    // Devuelve si el tokenizador analiza los casos especiales
    return this->tok.CasosEspeciales();
}


bool IndexadorHash::DevolverPasarAminuscSinAcentos () const{
    return this->tok.PasarAminuscSinAcentos();
    // Devuelve si el tokenizador pasa a minúsculas y sin acentos
}


bool IndexadorHash::DevolverAlmacenarPosTerm () const{
    return this->almacenarPosTerm;
    // Devuelve el valor de almacenarPosTerm
}


string IndexadorHash::DevolverDirIndice () const{
    // Devuelve "directorioIndice" (el directorio del disco duro donde se almacenará el índice)
    return this->directorioIndice;
}


int IndexadorHash::IndexadorHash::DevolverTipoStemming () const{
    return this->tipoStemmer;
    // Devolverá el tipo de stemming realizado en la indexación de acuerdo con el valor indicado en la variable privada "tipoStemmer"
} 


void IndexadorHash::ListarInfColeccDocs() const{
    cout << informacionColeccionDocs << endl;
    // Mostrar por pantalla: cout << informacionColeccionDocs << endl;
}

void IndexadorHash::ListarTerminos() const{
    // Mostrar por pantalla el contenido el contenido del campo privado "índice": cout << termino << '\t' << InformacionTermino << endl;
    for(auto& entrada : this->indice){
        cout << entrada.first << '\t' << entrada.second << endl;
    }
}

bool IndexadorHash::ListarTerminos(const string& nomDoc) const{
    // Devuelve true si nomDoc existe en la colección y muestra por pantalla todos los términos indexados del documento con nombre 
    //"nomDoc": cout << termino << '\t' << InformacionTermino << endl; . Si no existe no se muestra nada
    auto iterador = this->indiceDocs.find(nomDoc);
    if(iterador == this->indiceDocs.end()){
        return false;
    }

    int id = iterador->second.getId();

    for(const auto& termino : this->indice){
        const string& nombre = termino.first;
        const InformacionTermino& inf = termino.second;
        if(inf.apareceEnDoc(id)){
            cout << nombre << '\t' << inf << endl;
        }
    }

    return true;
} 


void IndexadorHash::ListarDocs() const{
    // Mostrar por pantalla el contenido el contenido del campo privado "indiceDocs": cout << nomDoc << '\t' << InfDoc << endl;
    for(const auto& e : indiceDocs){
        cout << e.first << '\t' << e.second << endl;
    }
}


bool IndexadorHash::ListarDocs(const string& nomDoc) const{
    // Devuelve true si nomDoc existe en la colección y muestra por pantalla el contenido del campo privado "indiceDocs" para el documento con nombre "nomDoc":
    // cout << nomDoc << '\t' << InfDoc << endl; . Si no existe no se muestra nada
    auto it = this->indiceDocs.find(nomDoc);
    if(it == this->indiceDocs.end()){
        return false;
    }
    cout << nomDoc << '\t' << it->second << endl;
    return true;
} 


