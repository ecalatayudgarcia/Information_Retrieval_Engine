#include "indexadorInformacion.h"
#include <fstream>

InfTermDoc::InfTermDoc(const InfTermDoc& otro){
    this->ft = otro.ft;
    this->posTerm = otro.posTerm;
}

InfTermDoc::InfTermDoc(){
    this->ft = 0;
}

InfTermDoc::~InfTermDoc(){
    this->ft = 0;
}

void InfTermDoc::incFt(){
    this->ft++;
}
void InfTermDoc::insertPos(const int pos){
    if (posTerm.empty()) posTerm.reserve(4);  
    this->posTerm.push_back(pos);
}

int InfTermDoc::getFt() const{
    return this->ft;
}
void InfTermDoc::setFt(int ft){
    this->ft = ft;
}

vector<int> InfTermDoc::getPosTerm() const{
    return this->posTerm;
}


InfTermDoc& InfTermDoc::operator=(const InfTermDoc & otro){
    if(this != &otro){
        this->ft = otro.ft;
        this->posTerm = otro.posTerm;
    }
    return *this;
}

ostream& operator<<(ostream& s, const InfTermDoc& p) {
    s << "ft: " << p.ft;
    // A continuación se mostrarían todos los elementos de p.posTerm ("posicion TAB posicion TAB ... 
    //posicion, es decir nunca finalizará en un TAB"): s << "\t" << posicion;
    for(int posicion : p.posTerm){
        s << "\t" << posicion;
    }
    return s;
}



InformacionTermino::InformacionTermino(const InformacionTermino& otro){
    this->ftc = otro.ftc;
    this->l_docs = otro.l_docs;
    this->cache_idDoc = -1;
    this->cache_infTermDoc = nullptr;
}

InformacionTermino::InformacionTermino (){
    this->ftc = 0;
    
    //this->l_docs.max_load_factor(0.25f);
}		// Inicializa ftc = 0

InformacionTermino::~InformacionTermino (){
    this->ftc = 0;
    l_docs.clear();
}		// Pone ftc = 0 y vacía l_docs

void InformacionTermino::incFtc(){
    this->ftc++;
    //reservar el termino (que va a aparecer en mas documentos) cuando empieza a ser frecuente
    //if (this->ftc == 5) {
    //    this->l_docs.reserve(8);
    //}
}

void InformacionTermino::guardarEnFichero(ofstream& f, bool almacenarPosTerm) const{
    //frecuencia global y en cuantos documentos aparece el termino
    f << this->ftc << " " << this->l_docs.size() << " ";
    //termino ftc ndocs idDocn ftDocn nPos posi posn 
    for (const auto& entrada : this->l_docs) {
        int idDoc = entrada.first;
        const InfTermDoc& infoEnDoc = entrada.second;
        
        f << idDoc << " " << infoEnDoc.getFt() << " ";
        
        if (almacenarPosTerm) {
            const vector<int>& posiciones = infoEnDoc.getPosTerm();
            f << posiciones.size() << " "; 
            for (int pos : posiciones) {
                f << pos << " ";
            }
        }
    }
    f << '\n'; 

}

void InformacionTermino::recuperarDeFichero(ifstream& f,bool almacenarPosTerm){
    int numDocs;
    f >> this->ftc >> numDocs;
    for (int i = 0; i < numDocs; i++) {
        int idDoc, ftDoc;
        f >> idDoc >> ftDoc;
        
        InfTermDoc infEnDoc;
        infEnDoc.setFt(ftDoc); 
        
        if (almacenarPosTerm) {
            int numPosiciones;
            f >> numPosiciones;
            for (int j = 0; j < numPosiciones; j++) {
                int pos;
                f >> pos;
                infEnDoc.insertPos(pos);
            }
        }
        this->l_docs[idDoc] = infEnDoc;
    }

}

void InformacionTermino::indexarEnDoc(const int id, InfTermDoc& inf){
    this->l_docs[id] = inf;
}

InfTermDoc& InformacionTermino::obtenerInfTermDoc(const int id){
    //el mismo termino es probable que cuando devuelve un termino la proxima vez que lo devuelva sea en el mismo doc
    //esto ahorra bastantes busquedas en el unordered_map
    if (id == cache_idDoc && cache_infTermDoc != nullptr) {
        return *cache_infTermDoc;
    }
    
    //si es un nuevo documento se busca entonces en el map
    InfTermDoc& ref = this->l_docs[id];
    this->cache_idDoc = id;
    this->cache_infTermDoc = &ref;
    
    return ref;
}

InformacionTermino& InformacionTermino::operator= (const InformacionTermino & otro){
    if(this != &otro){
        this->ftc = otro.ftc;
        this->l_docs = otro.l_docs;
        this->cache_idDoc = -1;
        this->cache_infTermDoc = nullptr;
    }
    return *this;
}

bool InformacionTermino::apareceEnDoc(const int doc) const{
    return l_docs.count(doc);
}

int InformacionTermino::getFtc(){
    return this->ftc;
}

void InformacionTermino::borrarDoc(int id){
    int ftDoc = this->l_docs[id].getFt();
    this->ftc = this->ftc - ftDoc;
    this->l_docs.erase(id);
    if (this->cache_idDoc == id) {
        this->cache_idDoc = -1;
        this->cache_infTermDoc = nullptr;
    }
}

ostream& operator<<(ostream& s, const InformacionTermino& p) {
    s << "Frecuencia total: " << p.ftc << "\tfd: " << p.l_docs.size();
    // A continuación se mostrarían todos los elementos de p.l_docs: s << "\tId.Doc: " << idDoc << "\t" << InfTermDoc;
    for(auto& x : p.l_docs){
        s << "\tId.Doc: " << x.first << "\t" << x.second;
    }
    
    return s;
}




InfDoc::InfDoc (const InfDoc &otro){
    this->idDoc = otro.idDoc;
    this->numPal = otro.numPal;	
    this->numPalSinParada = otro.numPalSinParada;	
    this->numPalDiferentes = otro.numPalDiferentes;	
    this->tamBytes = otro.tamBytes;	
    this->fechaModificacion = otro.fechaModificacion;
}

InfDoc::InfDoc(){
    this->idDoc = 0;
    this->numPal = 0;	
    this->numPalSinParada = 0;	
    this->numPalDiferentes = 0;	
    this->tamBytes = 0;	
    this->fechaModificacion = 0;
}
InfDoc::~InfDoc(){}

InfDoc& InfDoc::operator=(const InfDoc &otro){
    if(this != &otro){
        this->idDoc = otro.idDoc;
        this->numPal = otro.numPal;	
        this->numPalSinParada = otro.numPalSinParada;	
        this->numPalDiferentes = otro.numPalDiferentes;	
        this->tamBytes = otro.tamBytes;	
        this->fechaModificacion = otro.fechaModificacion;
    }
    
    return *this;
}

int InfDoc::getNumPal() const {return this->numPal;}
int InfDoc::getNumPalSinParada()const {return this->numPalSinParada;}
int InfDoc::getTamBytes() const {return this->tamBytes;}
int InfDoc::getNumPalDiferentes() const{return this->numPalDiferentes;}
time_t InfDoc::getFechaModificacion() const{return this->fechaModificacion;}


int InfDoc::getId()const{return this->idDoc;}
void InfDoc::setId(const int id){
    this->idDoc = id;
}
void InfDoc::incNumPal(){
    this->numPal++;
}
void InfDoc::incNumPalSinParada(){
    this->numPalSinParada++;
}
void InfDoc::incNumPalDiferentes(){
    this->numPalDiferentes++;
}
void InfDoc::setTamBytes(const int nbytes){
    this->tamBytes = nbytes;
}
void InfDoc::setModTime(const time_t time){
    this->fechaModificacion = time;
}

ostream& operator<<(ostream& s, const InfDoc& p) {
    s << "idDoc: " << p.idDoc << "\tnumPal: " << p.numPal << "\tnumPalSinParada: " << p.numPalSinParada << "\tnumPalDiferentes: " << p.numPalDiferentes << "\ttamBytes: " << p.tamBytes;

    return s;
}




InfColeccionDocs::InfColeccionDocs(const InfColeccionDocs &otro){
    this->numDocs = otro.numDocs;
    this->numTotalPal = otro.numTotalPal;	
    this->numTotalPalSinParada = otro.numTotalPalSinParada;
    this->numTotalPalDiferentes = otro.numTotalPalDiferentes;	
    this->tamBytes = otro.tamBytes;
}

InfColeccionDocs::InfColeccionDocs(){
    this->numDocs = 0;
    this->numTotalPal = 0;	
    this->numTotalPalSinParada = 0;
    this->numTotalPalDiferentes = 0;	
    this->tamBytes = 0;
}
InfColeccionDocs::~InfColeccionDocs(){}

InfColeccionDocs& InfColeccionDocs::operator= (const InfColeccionDocs &otro){
    if(this != &otro){
        this->numDocs = otro.numDocs;
        this->numTotalPal = otro.numTotalPal;	
        this->numTotalPalSinParada = otro.numTotalPalSinParada;
        this->numTotalPalDiferentes = otro.numTotalPalDiferentes;	
        this->tamBytes = otro.tamBytes;
    }
    return *this;
}

void InfColeccionDocs::incNumDocs(){this->numDocs++;}
void InfColeccionDocs::incNumTotalPal(){this->numTotalPal++;}
void InfColeccionDocs::incNumTotalPalSinParada(){this->numTotalPalSinParada++;}
void InfColeccionDocs::incNumTotalPalDiferentes(){this->numTotalPalDiferentes++;}
void InfColeccionDocs::incTamBytes(int t){this->tamBytes = this->tamBytes + t;}

void InfColeccionDocs::decNumDocs(){this->numDocs--;}
void InfColeccionDocs::decNumTotalPal(int n){this->numTotalPal = this->numTotalPal - n;}
void InfColeccionDocs::decNumTotalPalSinParada(int n){this->numTotalPalSinParada = this->numTotalPalSinParada - n;}
void InfColeccionDocs::decNumTotalPalDiferentes(){this->numTotalPalDiferentes--;}
void InfColeccionDocs::decTamBytes(int t){this->tamBytes = this->tamBytes - t;}


int InfColeccionDocs::getNumDocs() const {return this->numDocs;}
int InfColeccionDocs::getNumTotalPal()const{return this->numTotalPal;}
int InfColeccionDocs::getNumTotalPalSinParada()const{return this->numTotalPalSinParada;}
int InfColeccionDocs::getNumTotalPalDiferentes()const{return this->numTotalPalDiferentes;}
int InfColeccionDocs::getTamBytes()const{return this->tamBytes;}

ostream& operator<<(ostream& s, const InfColeccionDocs& p){
    s << "numDocs: " << p.numDocs << "\tnumTotalPal: " << p.numTotalPal << "\tnumTotalPalSinParada: " << p.numTotalPalSinParada << "\tnumTotalPalDiferentes: " << p.numTotalPalDiferentes << "\ttamBytes: " << p.tamBytes;

    return s;
}

InformacionTerminoPregunta::InformacionTerminoPregunta (const InformacionTerminoPregunta &otro){
    this->ft = otro.ft;
    this->posTerm = otro.posTerm;
}
InformacionTerminoPregunta::~InformacionTerminoPregunta (){
     this->ft = 0;
}
InformacionTerminoPregunta::InformacionTerminoPregunta (){
     this->ft = 0;
}
InformacionTerminoPregunta& InformacionTerminoPregunta::operator= (const InformacionTerminoPregunta &otro){
    if(this != &otro){
        this->ft = otro.ft;
        this->posTerm = otro.posTerm;
    }
    return *this;
}

void InformacionTerminoPregunta::incFt(){
    this->ft++;
}
void InformacionTerminoPregunta::insertarPos(int pos){
    this->posTerm.push_back(pos);
}

void InformacionTerminoPregunta::guardarEnFichero(ofstream& f, bool almacenarPosTerm) const {
    f << this->ft << " ";
    
    if (almacenarPosTerm) {
        f << this->posTerm.size() << " "; 
        for (int pos : this->posTerm) {
            f << pos << " ";
        }
    }
    f << '\n'; 
}

void InformacionTerminoPregunta::recuperarDeFichero(ifstream& f, bool almacenarPosTerm) {
    f >> this->ft;
    
    if (almacenarPosTerm) {
        int numPos;
        f >> numPos;
        for (int i = 0; i < numPos; i++) {
            int pos;
            f >> pos;
            this->posTerm.push_back(pos);
        }
    }
}

ostream& operator<<(ostream& s, const InformacionTerminoPregunta& p) {
    s << "ft: " << p.ft;
    // A continuación se mostrarían todos los elementos de p.posTerm ("posicion TAB posicion TAB ... posicion, es decir nunca finalizará en un TAB"): s << "\t" << posicion;
    for(int posicion : p.posTerm){
        s << "\t" << posicion;
    }
    return s;
}

InformacionPregunta::InformacionPregunta(const InformacionPregunta &otro) {
    this->numTotalPal = otro.numTotalPal;
    this->numTotalPalSinParada = otro.numTotalPalSinParada;
    this->numTotalPalDiferentes = otro.numTotalPalDiferentes;
}

InformacionPregunta::InformacionPregunta() {
    this->numTotalPal = 0;
    this->numTotalPalSinParada = 0;
    this->numTotalPalDiferentes = 0;
}

InformacionPregunta::~InformacionPregunta() {
    this->numTotalPal = 0;
    this->numTotalPalSinParada = 0;
    this->numTotalPalDiferentes = 0;
}

InformacionPregunta& InformacionPregunta::operator=(const InformacionPregunta &otro) {
    if(this != &otro) {
        this->numTotalPal = otro.numTotalPal;
        this->numTotalPalSinParada = otro.numTotalPalSinParada;
        this->numTotalPalDiferentes = otro.numTotalPalDiferentes;
    }
    return *this;
}

void InformacionPregunta::reset(){
    this->numTotalPal = 0;
    this->numTotalPalSinParada = 0;
    this->numTotalPalDiferentes = 0;
}

void InformacionPregunta::incNumTotalPal(){
    this->numTotalPal++;
}
void InformacionPregunta::incNumTotalPalSinParada(){
    this->numTotalPalSinParada++;
}
void InformacionPregunta::incNumTotalPalDiferentes(){
    this->numTotalPalDiferentes++;
}

int InformacionPregunta::getNumTotalPal() const{return this->numTotalPal;}
int InformacionPregunta::getNumTotalPalSinParada() const{return this->numTotalPalSinParada;}
int InformacionPregunta::getNumTotalPalDiferentes() const{return this->numTotalPalDiferentes;}


ostream& operator<<(ostream& s, const InformacionPregunta& p){
    s << "numTotalPal: " << p.numTotalPal << "\tnumTotalPalSinParada: "<< p.numTotalPalSinParada << "\tnumTotalPalDiferentes: " << p.numTotalPalDiferentes;

    return s;
}
