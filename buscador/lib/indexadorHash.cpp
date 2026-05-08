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

    this->indice.reserve(40000);
}

IndexadorHash::IndexadorHash(const string& directorioIndexacion){
    RecuperarIndexacion(directorioIndexacion);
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


bool IndexadorHash::Indexar(const string& ficheroDocumentos){
    // Devuelve true si consigue crear el índice para la colección de documentos detallada en ficheroDocumentos, el cual contendrá un nombre de 
    // documento por línea. Los añadirá a los ya existentes anteriormente en el índice.
    // Devuelve falso si no finaliza la indexación (p.ej. por falta de memoria), mostrando el mensaje de error correspondiente, indicando el documento y 
    // término en el que se ha quedado, dejando en memoria lo que se haya indexado hasta ese momento.
    // En el caso que aparezcan documentos repetidos, documentos que no existen o que ya estuviesen previamente indexados 
    // (ha de coincidir el nombre del documento y el directorio en que se encuentre), se devolverá true, mostrando el mensaje de excepción correspondiente, 
    // y se re-indexarán (borrar el documento previamente indexado e indexar el nuevo) en caso que la fecha de modificación del documento sea más reciente 
    // que la almacenada previamente (class "InfDoc" campo "fechaModificacion"). Los casos de reindexación mantendrán el mismo idDoc.
    
    ifstream inputLimpieza(ficheroDocumentos.c_str());
    string archivoBorrar;
    if (inputLimpieza) {
        while (getline(inputLimpieza, archivoBorrar)) {
            if (archivoBorrar.length() > 0) {
                string archivoTK = archivoBorrar + ".tk";
                remove(archivoTK.c_str()); 
            }
        }
        inputLimpieza.close();
    }

    this->tok.TokenizarListaFicheros(ficheroDocumentos);
    
    ifstream input;
    input.open(ficheroDocumentos.c_str());
    thread_local string archivo;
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
            
            err = stat(archivo.c_str(), &dir);
       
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
    thread_local string token; 
    InfDoc infDoc;
    
    stemmerPorter st;
    int posicion = 0;
    
    struct stat metadatos;
    int tamBytesDoc = 0;
    time_t fechaModDoc = 0;
    if(stat(doc.c_str(), &metadatos) == 0){
        tamBytesDoc = metadatos.st_size;
        fechaModDoc = metadatos.st_mtime;
    }else{
        cerr << "ERROR: No se pudieron leer los metadatos de: " << doc << endl;
        return false;
    }

    string docTK = doc + ".tk";
    char buf_in[65536];
    i.rdbuf()->pubsetbuf(buf_in, 65536);
    i.open(docTK.c_str());

    if(!i){ 
        cerr << "ERROR: No existe el archivo: " << doc << endl; 
        return false; 
    } 
    else{

        auto it = this->indiceDocs.find(doc);
        if(it == this->indiceDocs.end()){ //si este documento no estaba en la coleccion
            infDoc.setId(this->indiceDocs.size() + 1);
            this->informacionColeccionDocs.incNumDocs();
            this->indiceDocs[doc] = infDoc;
        } else {//si el documento YA EXISTIA EN LA COLECCION (reindexando un documento)
            //en estos casos hay que evitar que los terminos se vuelvan a contar
            cerr << "ERROR: El documento " << doc << " ya estaba indexado." << endl;
            InfDoc& docActual = this->indiceDocs[doc];
            // BASANDONOS EN LA FECHA D EMODIFICACION
            // SI EL ARCHIVO NO HA CAMBIADO NO SE PROCESA
            if(fechaModDoc > docActual.getFechaModificacion()){ //Si el archivo ha sido modificado
                int idViejo = docActual.getId();
                for(auto itTerm = this->indice.begin(); itTerm != this->indice.end();){ //para cada termino
                    InformacionTermino& info = itTerm->second;
                    if(info.apareceEnDoc(idViejo)){//si aparece en el documento que ha cambiado se borra
                        info.borrarDoc(idViejo);
                        if(info.getFtc() <= 0){
                            itTerm = this->indice.erase(itTerm);
                            this->informacionColeccionDocs.decNumTotalPalDiferentes();
                        } else {
                            ++itTerm;
                        }
                    } else {
                        ++itTerm;
                    }
                }
                this->informacionColeccionDocs.decNumTotalPal(docActual.getNumPal());
                this->informacionColeccionDocs.decNumTotalPalSinParada(docActual.getNumPalSinParada());
                this->informacionColeccionDocs.decTamBytes(docActual.getTamBytes());
                docActual.setEstadisticas(0,0,0);
                
            } else {//caso en el que se quiere indexar un archivo que NO HA CAMBIADO
                i.close();
                return true; 
            }
        }

        InfDoc& docActual = this->indiceDocs[doc];
        int idDoc = docActual.getId();
        docActual.setTamBytes(tamBytesDoc);
        docActual.setModTime(fechaModDoc);
        this->informacionColeccionDocs.incTamBytes(tamBytesDoc);
        try{
            while(getline(i, token)){ 
                if(token.length() != 0){ 
                    
                    this->informacionColeccionDocs.incNumTotalPal();
                    docActual.incNumPal();
                    
                    if(this->tipoStemmer > 0){ 
                        st.stemmer(token, this->tipoStemmer);
                    }

                    if(this->stopWordsFiltradas.count(token)){
                        posicion++; 
                        continue;
                    }

                    this->informacionColeccionDocs.incNumTotalPalSinParada();
                    docActual.incNumPalSinParada();
                    
                    auto itTerm = this->indice.find(token);
                    if(itTerm == this->indice.end()){
                        this->informacionColeccionDocs.incNumTotalPalDiferentes();
                        itTerm = this->indice.insert(make_pair(token, InformacionTermino())).first; //first devuelve el puntero
                        //al elemento recien creado para no tener que buscarlo en las siguientes lineas de nuevo
                        //antes hacia en este if un count y debajo indice[token] lo que hacia que se calculase el hash 2 veces
                    }
                    InformacionTermino& infoTerm = itTerm->second;
                    infoTerm.incFtc();

                    InfTermDoc& infoEnDoc = infoTerm.obtenerInfTermDoc(idDoc);

                    if(infoEnDoc.getFt() == 0){
                        docActual.incNumPalDiferentes();
                    }

                    infoEnDoc.incFt();
                    if(this->almacenarPosTerm){
                        infoEnDoc.insertPos(posicion);
                    }

                    posicion++;
                } 
            }
    
            i.close();
            return true; 
        }catch(std::bad_alloc& e){
            cerr << "ERROR: Falta de memoria. Documento: " << doc << ", Termino: " << token << endl;
            return false;
        }
    }   
}

bool IndexadorHash::IndexarDirectorio(const string& dirAIndexar){
    struct stat dir;
    // Compruebo la existencia del directorio
    int err=stat(dirAIndexar.c_str(), &dir);
    if(err==-1 || !S_ISDIR(dir.st_mode)){
        return false;
    }else {
        // Hago una lista en un fichero con find>fich
        string cmd="find "+dirAIndexar+" -type f -follow |sort > .lista_fich";
        system(cmd.c_str());
        return Indexar(".lista_fich");
    }
    
    return true;
}

bool IndexadorHash::GuardarIndexacion() const {
    
    string dir = this->directorioIndice;
    
    if (dir.empty()) {
        dir = ".";
    }

    struct stat st;
    if (stat(dir.c_str(), &st) == -1) { //si no existe el directorio, crearlo
        if (mkdir(dir.c_str(), 0777) == -1) {
            cerr << "ERROR: No se pudo crear el directorio de indexacion: " << dir << endl;
            return false;
        }
    } else if (!S_ISDIR(st.st_mode)) { //si no es un directorio, error
        cerr << "ERROR: El nombre " << dir << " existe pero no es un directorio." << endl;
        return false;
    }

    string rutaConfig = dir + "/config.txt"; //archivo config, parametros generales del indexador
    ofstream fConf(rutaConfig);
    if (!fConf) { return false; } 
    //cada atributo de la clase por linea
    fConf << this->ficheroStopWords << '\n';
    fConf << this->tok.DelimitadoresPalabra() << '\n';
    fConf << this->tok.CasosEspeciales() << '\n';
    fConf << this->tok.PasarAminuscSinAcentos() << '\n';
    fConf << this->tipoStemmer << '\n';
    fConf << this->almacenarPosTerm << '\n';
    //la informacion de documentos en una unica linea
    fConf << this->informacionColeccionDocs.getNumDocs() << " "
          << this->informacionColeccionDocs.getNumTotalPal() << " "
          << this->informacionColeccionDocs.getNumTotalPalSinParada() << " "
          << this->informacionColeccionDocs.getNumTotalPalDiferentes() << " "
          << this->informacionColeccionDocs.getTamBytes() << '\n';
          
    fConf.close();


    string rutaDocs = dir + "/documentos.txt"; //documentos indexados
    ofstream fDocs(rutaDocs);
    if (!fDocs) { return false; }

    fDocs << this->indiceDocs.size() << '\n'; 

    for (const auto& entrada : this->indiceDocs) {
        const string& nomDoc = entrada.first;
        const InfDoc& info = entrada.second;
        //en una linea todo el map<nomDoc, InfDoc> separados por espacios
        fDocs << nomDoc << " " 
              << info.getId() << " " 
              << info.getNumPal() << " " 
              << info.getNumPalSinParada() << " "
              << info.getNumPalDiferentes() << " " 
              << info.getTamBytes() << " "
              << info.getFechaModificacion() << '\n';
    }
    fDocs.close();

    string rutaTerms = dir + "/terminos.txt";
    ofstream fTerms(rutaTerms);
    if (!fTerms) { return false; }

    fTerms << this->indice.size() << '\n';

    for (const auto& entrada : this->indice) {
        const string& termino = entrada.first;
        fTerms << termino << " ";
        entrada.second.guardarEnFichero(fTerms, this->almacenarPosTerm); 
    }
    fTerms.close();

    string rutaPreg = dir + "/pregunta.txt";
    ofstream fPreg(rutaPreg);
    if (!fPreg) { return false; }

    if (this->pregunta.empty()) {
        fPreg << "0\n"; //Si no hay pregunta se guarda un 0
    } else {
        fPreg << "1\n"; 
        fPreg << this->pregunta << '\n'; // pregunta original en una linea

        //siguiente linea estadisticas de la pregunta (3) separadas por espacios
        fPreg << this->infPregunta.getNumTotalPal() << " "
              << this->infPregunta.getNumTotalPalSinParada() << " "
              << this->infPregunta.getNumTotalPalDiferentes() << '\n';

        //unordered map de la pregunta
        fPreg << this->indicePregunta.size() << '\n';

        // Recorremos el mapa y le pedimos a cada clase que se guarde
        for (const auto& entrada : this->indicePregunta) {
            fPreg << entrada.first << " ";
            // Le pedimos a InformacionTerminoPregunta que se escriba a sí misma
            entrada.second.guardarEnFichero(fPreg, this->almacenarPosTerm); 
        }
    }
    fPreg.close();

    return true;
}


bool IndexadorHash::RecuperarIndexacion (const string& directorioIndexacion){
    string dir = directorioIndexacion;
    if (dir.empty()) {
        dir = ".";
    }

    //VACIAR LA MEMORIA ACTUAL
    this->indice.clear();
    this->indiceDocs.clear();
    this->VaciarIndicePreg();
    this->stopWords.clear();
    this->stopWordsFiltradas.clear();

    ifstream fConf(dir + "/config.txt");
    if (!fConf) { return false; } 

    // Leer strings con espacios (Usamos getline)
    getline(fConf, this->ficheroStopWords);
    
    string delimitadores;
    getline(fConf, delimitadores);
    bool casosEspeciales, minuscSinAcentos;
    fConf >> casosEspeciales >> minuscSinAcentos >> this->tipoStemmer >> this->almacenarPosTerm;

    this->tok.DelimitadoresPalabra(delimitadores);
    this->tok.CasosEspeciales(casosEspeciales);
    this->tok.PasarAminuscSinAcentos(minuscSinAcentos);
    
    this->cargarStopWords(this->ficheroStopWords);
    this->directorioIndice = dir;

    int nDocs, nPal, nPalSinStop, nPalDif, tBytes;
    fConf >> nDocs >> nPal >> nPalSinStop >> nPalDif >> tBytes;
    this->informacionColeccionDocs.setValores(nDocs, nPal, nPalSinStop, nPalDif, tBytes);
    
    fConf.close();

    ifstream fDocs(dir + "/documentos.txt");
    if (!fDocs) { return false; }

    int numDocsEnFichero;
    fDocs >> numDocsEnFichero;

    for (int i = 0; i < numDocsEnFichero; i++) {
        string nomDoc;
        int id, npal, npalsin, npaldif, bytes;
        time_t fecha;

        fDocs >> nomDoc >> id >> npal >> npalsin >> npaldif >> bytes >> fecha;
        
        InfDoc docInfo;
        docInfo.setId(id);
        docInfo.setTamBytes(bytes);
        docInfo.setModTime(fecha);
        docInfo.setEstadisticas(npal, npalsin, npaldif); 
        
        this->indiceDocs[nomDoc] = docInfo;
    }
    fDocs.close();


    ifstream fTerms(dir + "/terminos.txt");
    if (!fTerms) { return false; }

    int numTerminos;
    fTerms >> numTerminos;

    for (int i = 0; i < numTerminos; i++) {
        string termino;
        fTerms >> termino;
        
        InformacionTermino infoTerm;
        infoTerm.recuperarDeFichero(fTerms, this->almacenarPosTerm);
        this->indice[termino] = infoTerm;
    }
    fTerms.close();


    ifstream fPreg(dir + "/pregunta.txt");
    if (fPreg) { 
        int hayPregunta;
        fPreg >> hayPregunta;
        
        if (hayPregunta == 1) {
            string basura; getline(fPreg, basura); 
            
            getline(fPreg, this->pregunta);
            
            int pTotales, pSinParada, pDif;
            fPreg >> pTotales >> pSinParada >> pDif;
            this->infPregunta.setValores(pTotales, pSinParada, pDif);
            
            int tamPregunta;
            fPreg >> tamPregunta;
            for (int i = 0; i < tamPregunta; i++) {
                string termPreg;
                fPreg >> termPreg;
                
                InformacionTerminoPregunta infoTPreg;
                infoTPreg.recuperarDeFichero(fPreg, this->almacenarPosTerm);
                this->indicePregunta[termPreg] = infoTPreg;
            }
        }
        fPreg.close();
    }

    return true;
    
}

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

        if(this->stopWordsFiltradas.count(token) > 0){ //es palabra de parada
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
        this->stopWords.insert(tok);
        if(this->tipoStemmer > 0){
            stemmer.stemmer(tok,this->tipoStemmer);
            this->stopWordsFiltradas.insert(tok);
        }else{
            this->stopWordsFiltradas.insert(tok);
        }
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
    if(pregunta.empty() || this->indicePregunta.empty()){
        return false;
    }
    inf = this->infPregunta;

    return true;
}

const InformacionTermino* IndexadorHash::Devuelve(const string& termino) const {
    string wordTratada = termino;
    if (this->tok.PasarAminuscSinAcentos()) {
        list<string> tokens;
        this->tok.Tokenizar(termino, tokens);
        wordTratada = tokens.front();
    }
    if (this->tipoStemmer > 0) {
        stemmerPorter st;
        st.stemmer(wordTratada, this->tipoStemmer);
    }
    auto it = this->indice.find(wordTratada);
    if (it == this->indice.end()) return nullptr;
    return &it->second;  
}

bool IndexadorHash::Devuelve(const string& word, InformacionTermino& inf) const{
    // Devuelve true si word (aplicándole el tratamiento de stemming y mayúsculas correspondiente) está indexado, devolviendo su información almacenada "inf". 
    //En caso que no esté, devolvería "inf" vacío
    list<string> tokens;
    string wordTratada = word;
    if(this->tok.PasarAminuscSinAcentos()){
        this->tok.Tokenizar(word,tokens);
        wordTratada = tokens.front();
    }
    if(this->tipoStemmer > 0){
        stemmerPorter st;
        st.stemmer(wordTratada,this->tipoStemmer);
    }
    auto it = this->indice.find(wordTratada);
    if(it == this->indice.end()){
        inf = InformacionTermino();
        return false;
    }
    inf = it->second;
    return true;
} 

bool IndexadorHash::Devuelve(const string& word, const string& nomDoc, InfTermDoc& InfDoc) const{
    // Devuelve true si word (aplicándole el tratamiento de stemming y mayúsculas correspondiente) está indexado y aparece en el documento de nombre nomDoc, 
    //en cuyo caso devuelve la información almacenada para word en el documento. En caso que no esté, devolvería "InfDoc" vacío
    list<string> tokens;
    string wordTratada = word;
    if(this->tok.PasarAminuscSinAcentos()){
        this->tok.Tokenizar(word,tokens);
        wordTratada = tokens.front();
    }
    if(this->tipoStemmer > 0){
        stemmerPorter st;
        st.stemmer(wordTratada,this->tipoStemmer);
    }
    auto it = this->indice.find(wordTratada);
    if(it == this->indice.end()){
        InfDoc = InfTermDoc();
        return false;
    }
    
    auto itDoc = this->indiceDocs.find(nomDoc);
    if(itDoc == this->indiceDocs.end()){
        InfDoc = InfTermDoc();
        return false;
    }
    int idDoc = itDoc->second.getId();

    InformacionTermino infoTerm = it->second;
    
    if(infoTerm.apareceEnDoc(idDoc)){
        InfDoc = infoTerm.obtenerInfTermDoc(idDoc);
        return true;
    }
    
    InfDoc = InfTermDoc();
    return false;
}  

bool IndexadorHash::Existe(const string& word) const{
    // Devuelve true si word (aplicándole el tratamiento de stemming y mayúsculas correspondiente) aparece como término indexado
    list<string> tokens;
    string wordTratada = word;
    if(this->tok.PasarAminuscSinAcentos()){
        this->tok.Tokenizar(word,tokens);
        wordTratada = tokens.front();
    }
    if(this->tipoStemmer > 0){
        stemmerPorter st;
        st.stemmer(wordTratada,this->tipoStemmer);
    }
    auto it = this->indice.find(wordTratada);
    if(it == this->indice.end()){
    
        return false;
    }

    return true;
}	 


bool IndexadorHash::BorraDoc(const string& nomDoc){
    // Devuelve true si nomDoc está indexado y se realiza el borrado de todos los términos del documento y del documento en los campos 
    // privados "indiceDocs" e "informacionColeccionDocs"
    auto it = this->indiceDocs.find(nomDoc);
    if(it == this->indiceDocs.end()){
        return false;   
    }
    int id = it->second.getId();

    for(auto itTerm = this->indice.begin(); itTerm != this->indice.end();){ 
        InformacionTermino& inf = itTerm->second; 
        
        if(inf.apareceEnDoc(id)){
            inf.borrarDoc(id); 

            if(inf.getFtc() <= 0){ 
                itTerm = this->indice.erase(itTerm); //erase devuelve el iterador al siguiente
                this->informacionColeccionDocs.decNumTotalPalDiferentes();
            } else {
                ++itTerm; 
            }
        } else {
            ++itTerm;
        }
    }
    //una vez borrado del indice de terminos los documentos hay que actualizar las estadisticas de la coleccion
    int numPal = it->second.getNumPal();
    int numPalSinStop = it->second.getNumPalSinParada();
    int tamBytes = it->second.getTamBytes();

    this->indiceDocs.erase(nomDoc);

    this->informacionColeccionDocs.decNumDocs();
    this->informacionColeccionDocs.decNumTotalPal(numPal);
    this->informacionColeccionDocs.decNumTotalPalSinParada(numPalSinStop);
    this->informacionColeccionDocs.decTamBytes(tamBytes);
    
    return true;
} 


void IndexadorHash::VaciarIndiceDocs(){
    // Borra todos los términos del índice de documentos: toda la indexación de documentos.
    
    while(!this->indiceDocs.empty()){
        auto it = this->indiceDocs.begin();
        this->BorraDoc(it->first);    
    }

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


/*
sudo perf record -g -- ./tiempo
sudo perf report --stdio -g > reporte_rendimiento.txt

valgrind --tool=massif ./tiempo
ms_print massif.out.XXXX > reporte_memoria.txt
*/