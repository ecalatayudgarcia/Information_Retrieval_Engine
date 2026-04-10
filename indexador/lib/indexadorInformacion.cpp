#include "indexadorInformacion.h"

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
    this->posTerm.push_back(pos);
}

int InfTermDoc::getFt() const{
    return this->ft;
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
}

InformacionTermino::InformacionTermino (){
    this->ftc = 0;
}		// Inicializa ftc = 0

InformacionTermino::~InformacionTermino (){
    this->ftc = 0;
    l_docs.clear();
}		// Pone ftc = 0 y vacía l_docs

void InformacionTermino::incFtc(){
    this->ftc++;
}

void InformacionTermino::indexarEnDoc(const int id, InfTermDoc& inf){
    this->l_docs[id] = inf;
}

InfTermDoc& InformacionTermino::obtenerInfTermDoc(const int id){
    return this->l_docs[id];
}

InformacionTermino& InformacionTermino::operator= (const InformacionTermino & otro){
    if(this != &otro){
        this->ftc = otro.ftc;
        this->l_docs = otro.l_docs;
    }
    return *this;
}

bool InformacionTermino::apareceEnDoc(const int doc) const{
    return l_docs.count(doc);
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

ostream& operator<<(ostream& s, const InformacionPregunta& p){
    s << "numTotalPal: " << p.numTotalPal << "\tnumTotalPalSinParada: "<< p.numTotalPalSinParada << "\tnumTotalPalDiferentes: " << p.numTotalPalDiferentes;

    return s;
}
