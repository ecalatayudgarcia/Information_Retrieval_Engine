#include "tokenizador.h"
#include <unordered_map>
#include <vector>
#include <fstream>
#include <sys/stat.h>

Tokenizador::Tokenizador(const string& delimitadoresPalabra, const bool& kcasosEspeciales, const bool& minuscSinAcentos){
    
    DelimitadoresPalabra(delimitadoresPalabra);
    this->casosEspeciales = kcasosEspeciales;
    this->pasarAminuscSinAcentos = minuscSinAcentos;

}

Tokenizador::Tokenizador(const Tokenizador& otro){
    DelimitadoresPalabra(otro.delimiters);
    this->casosEspeciales = otro.casosEspeciales;
    this->pasarAminuscSinAcentos = otro.pasarAminuscSinAcentos;
}

Tokenizador::Tokenizador(){
    this->delimiters=",;:.-/+*\\ '\"{}[]()<>¡!¿?&#=\t@";
    this->casosEspeciales = true;
    this->pasarAminuscSinAcentos = false;
}

Tokenizador::~Tokenizador(){
    this->delimiters="";
}

Tokenizador& Tokenizador::operator=(const Tokenizador& otro){
    
    if (this != &otro){
        Tokenizador(otro);
    }

    return *this;
}


void  Tokenizador::Tokenizar(const string& str, list<string>& tokens) const{ 
    tokens.clear();
    string::size_type lastPos = str.find_first_not_of(delimiters,0); 
    string::size_type pos = str.find_first_of(delimiters,lastPos); 
    
    while(string::npos != pos || string::npos != lastPos) 
    { 
        tokens.push_back(str.substr(lastPos, pos - lastPos)); 
        lastPos = str.find_first_not_of(delimiters, pos); 
        pos = str.find_first_of(delimiters, lastPos); 
    } 
}

bool Tokenizador::Tokenizar (const string& NomFichEntr, const string& NomFichSal) const{ 
    ifstream i; 
    ofstream f; 
    string cadena; 
    list<string> tokens; 
    
    i.open(NomFichEntr.c_str()); 
    if(!i){ 
        cerr << "ERROR: No existe el archivo: " << NomFichEntr << endl; 
        return false; 
    } 
    else{ 
        while(!i.eof()){ 
            cadena=""; 
            getline(i, cadena); 
            if(cadena.length()!=0){ 
                Tokenizar(cadena, tokens); 
            } 
        } 
    } 
    
    i.close(); 
    
    f.open(NomFichSal.c_str()); 
    list<string>::iterator itS; 
    for(itS= tokens.begin();itS!= tokens.end();itS++) {   
        f << (*itS) << endl; 
    }
    
    f.close(); 
    return true; 
}

bool Tokenizador::Tokenizar (const string & i) const{
    string nomsalida = i + ".tk";
    return Tokenizar(i,nomsalida);
}

bool Tokenizador::TokenizarListaFicheros (const string& i) const{
    
    struct stat dir;
    int err=stat(i.c_str(), &dir);
    if(err != 0){
        cerr << "ERROR: No existe el archivo: " << i << endl;
        return false;
    }

    if(S_ISDIR(dir.st_mode)){
        cerr << "ERROR: Es un directorio: " << i << endl;
        return false;
    }

    ifstream input;
    input.open(i.c_str());
    string archivo;
    bool todos = true;
    bool resultado = false;
    if (!input){
        cerr << "ERROR: fallo al abrir el archivo: " << i << endl;
        return false;
    }else{
        while(!input.eof()){
            archivo = "";
            getline(input,archivo);
            err = stat(archivo.c_str(), &dir);

            if(S_ISDIR(dir.st_mode)){
                cerr << "ERROR: Es un directorio: " << archivo << endl;
                todos = false;
            }
            else if(archivo.length() != 0){
                resultado = Tokenizar(archivo);
                if(!resultado){
                    todos = false;
                }
            }
        }
    }

    return todos;

}

bool Tokenizador::TokenizarDirectorio (const string& dirAIndexar) const {
    struct stat dir;
    // Compruebo la existencia del directorio
    int err=stat(dirAIndexar.c_str(), &dir);
    if(err==-1 || !S_ISDIR(dir.st_mode)){
        return false;
    }else {
        // Hago una lista en un fichero con find>fich
        string cmd="find "+dirAIndexar+" -follow |sort > .lista_fich";
        system(cmd.c_str());
        return TokenizarListaFicheros(".lista_fich");
    }
}

void Tokenizador::DelimitadoresPalabra(const string& nuevoDelimiters){
    vector<bool> visto(256,false);
    string resultado = "";

    for(unsigned char c : nuevoDelimiters){
        if(!visto[c]){
            resultado += c;
            visto[c] = true;
        }
    }

    this->delimiters = resultado;
}

void Tokenizador::AnyadirDelimitadoresPalabra(const string& nuevoDelimiters){
    string nuevo = delimiters + nuevoDelimiters;
    DelimitadoresPalabra(nuevo);
}

string Tokenizador::DelimitadoresPalabra() const{
    return delimiters;
} 

void Tokenizador::CasosEspeciales (const bool& nuevoCasosEspeciales){
    this->casosEspeciales = nuevoCasosEspeciales;
} 

bool Tokenizador::CasosEspeciales (){
    return this->casosEspeciales;
}

void Tokenizador::PasarAminuscSinAcentos (const bool& nuevoPasarAminuscSinAcentos){
    this->pasarAminuscSinAcentos = nuevoPasarAminuscSinAcentos;
}
bool Tokenizador::PasarAminuscSinAcentos (){
    return this->pasarAminuscSinAcentos;
}


ostream& operator<<(ostream& os, const Tokenizador& t){
    os << "DELIMITADORES: " << t.delimiters << " TRATA CASOS ESPECIALES: " << t.casosEspeciales << " PASAR A MINUSCULAS Y SIN ACENTOS: " << t.pasarAminuscSinAcentos;
    return os;
}
