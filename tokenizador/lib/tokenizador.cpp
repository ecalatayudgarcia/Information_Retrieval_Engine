#include "tokenizador.h"
#include <unordered_map>
#include <vector>
#include <fstream>
#include <sys/stat.h>
#include <cstring>

//En esta tabla aunque salga un NUMERO relamente son caracteres especiales, que al mirar seguiran siendo el mismo
//cuando se accede por NORMALIZAR[unsigned char] esta cogiendo el valor del byte del char
static const unsigned char NORMALIZAR[256] = {
    // 0-31: Caracteres de control (se mantienen igual)
    0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,
    // 32-64: Espacio, puntuación y números (se mantienen igual)
    ' ','!','"','#','$','%','&','\'','(',')','*','+',',','-','.','/',
    '0','1','2','3','4','5','6','7','8','9',':',';','<','=','>','?','@',
    //65-90: MAYÚSCULAS A-Z -> aqui son minusculas
    'a','b','c','d','e','f','g','h','i','j','k','l','m','n','o','p','q','r','s','t','u','v','w','x','y','z',
    // 91-126: Símbolos [ \ ] ^ _ ` y minúsculas a-z (se mantienen igual)
    '[','\\',']','^','_','`','a','b','c','d','e','f','g','h','i','j','k','l','m','n','o','p','q','r','s','t','u','v','w','x','y','z',
    '{','|','}','~',127,
    // 128-191: Caracteres extendidos y símbolos ISO (se mantienen igual)
    128,129,130,131,132,133,134,135,136,137,138,139,140,141,142,143,144,145,146,147,148,149,150,151,152,153,154,155,156,157,158,159,
    160,161,162,163,164,165,166,167,168,169,170,171,172,173,174,175,176,177,178,179,180,181,182,183,184,185,186,187,188,189,190,191,
    // 192-223: MAYÚSCULAS ACENTUADAS -> minúsculas sin acento
    'a','a','a','a','a','a',198,'c','e','e','e','e','i','i','i','i',208,'n','o','o','o','o','o',215,216,'u','u','u','u','y',222,223,
    // 224-255: minúsculas acentuadas -> minúsculas sin acento
    'a','a','a','a','a','a',230,'c','e','e','e','e','i','i','i','i',240,'n','o','o','o','o','o',247,248,'u','u','u','u','y',254,255
};


Tokenizador::Tokenizador(const string& delimitadoresPalabra, const bool& kcasosEspeciales, const bool& minuscSinAcentos){
    
    
    this->casosEspeciales = kcasosEspeciales;
    this->pasarAminuscSinAcentos = minuscSinAcentos;
    DelimitadoresPalabra(delimitadoresPalabra);
}

Tokenizador::Tokenizador(const Tokenizador& otro){
    
    this->casosEspeciales = otro.casosEspeciales;
    this->pasarAminuscSinAcentos = otro.pasarAminuscSinAcentos;
    DelimitadoresPalabra(otro.delimiters);
}

Tokenizador::Tokenizador(){
    
    this->casosEspeciales = true;
    this->pasarAminuscSinAcentos = false;
    DelimitadoresPalabra(",;:.-/+*\\ '\"{}[]()<>?!??&#=\t@");
}

Tokenizador::~Tokenizador(){
    this->delimiters="";
}

Tokenizador& Tokenizador::operator=(const Tokenizador& otro){
    if (this != &otro) {
        this->delimiters = otro.delimiters;
        this->casosEspeciales = otro.casosEspeciales;
        this->pasarAminuscSinAcentos = otro.pasarAminuscSinAcentos;
 
    }
    return *this;
}


void Tokenizador::Tokenizar(const string& cadenaEntrada, list<string>& tokens) const {
    tokens.clear();
    string str = cadenaEntrada;
    
    if (pasarAminuscSinAcentos) {
        convertirMinuscAcentos(str);
    }

    
    const size_t len = str.size();
    size_t i = 0;
    
    while (i < len) {
        bool empiezaPorComa = false;
        
        //equivalente al first_not_of:
        while(i < len && delim[(unsigned char)str[i]]){
            //si se pasa por un punto/coma Y ES DELIMITADOR, puede ser el caso especial numero decimal
            if( heuristicaDecimales &&  (str[i] == '.' ||  str[i] == ',') ){
                //ademas, para que sea un numero, debe haber detras de ./, un digito
                if(i + 1 < len && isdigit(str[i+1])){
                    empiezaPorComa = true;
                    break; //i se queda en el delimitador ./, para poder filtrarlo ahora
                }
            }
            i++;
        }

        if(i >= len) break;
        size_t inicio = i;
        size_t fin = i;
        bool token_guardado = false;

        if (casosEspeciales) {
            //URL
            if (str.compare(i, 5, "http:") == 0 || 
                str.compare(i, 6, "https:") == 0 || 
                str.compare(i, 4, "ftp:") == 0) {
                
                //equivalente a fin = str.find_first_of(" \t\r\n", inicio);
                while(fin < len && str[fin] != ' ' && str[fin] != '\t' && str[fin] != '\n' && str[fin] != '\r'){
                    fin++;
                }
                
                tokens.push_back(str.substr(inicio, fin - inicio));
                i = fin;
                token_guardado = true;
            
                //NUMEROS DECIMALES
            } 
            
            if(!token_guardado && heuristicaDecimales && (empiezaPorComa || isdigit(str[i])) ){ 
                //EL NUMERO TERMINA SI hay ' ', cualquier separador, ./, seguido de ' ',  %$ seguido de ' '
                bool valido = true;
                bool existePuntoComa = false;
                if(empiezaPorComa) existePuntoComa = true;
                size_t fin_original = i;
                //bucle que encuentra el final del numero con las condiciones anteriores
                while(fin < len){
                    //cout << "procesando: " << str[fin] << endl;
                    if(isdigit(str[fin])){
                        fin ++; //mientras sea digito el numero sigue
                    }else if( str[fin] == '.' || str[fin] == ',' ){
                        if (fin + 1 < len && isdigit(str[fin+1])){
                            existePuntoComa = true;
                            fin++;
                        }else{
                            valido = false;
                            break;
                        }
                    }else if(str[fin] == '%' || str[fin] == '$'){
                        if (fin + 1 < len && str[fin+1] == ' '){
                            break;
                        }else{
                            valido = false;
                            break;
                        }   
                    }else if( delim[(unsigned char)str[fin]]){
                        //entra aqui si es ' ' o cualquier delimitador, en cuyo caso acaba el numero directamente
                        break;
                    }else{
                        //si es CUALQUIER OTRA COSA (como una fecha) no es un caso especial
                        valido = false;
                        break;
                    }
                }
                //si es SOLo ,X se añade 0 delante (inicio no se habria desplazado a la izquierda)
                if (valido && existePuntoComa){
                    if(empiezaPorComa){
                        string token = '0' + str.substr(inicio, fin - inicio);
                        tokens.push_back(token);
                    }else{
                        tokens.push_back(str.substr(inicio, fin - inicio));
                    }
                    i = fin;
                    token_guardado = true;
                }else{
                    fin = fin_original;
                    if(empiezaPorComa){
                        inicio++;
                        fin++;
                    }
                }

            } 
            
            if(!token_guardado && heuristicaEmail){
                //buscar un @ y descartar dos
                size_t k = fin; // iterador
                bool existeArroba = false;
                bool valido = false;
                while(k < len){
                    if(str[k] == '@'){
                        if(existeArroba){//si existen dos arrobas, no es un email
                            valido = false;
                   
                            break;
                        }else if(k +1 < len && !delim[(unsigned char) str[k+1]]){ //el @ DEBE ir seguido de un caracter no delimitador
                            existeArroba = true;
                            valido = true;
                            k++;
                        }else{//si el @ va seguido de un delimitador, no es un email
                            valido = false;
                   
                            break;
                        }
                    }else if(str[k] == '.' || str[k] == '-' || str[k] == '_'){
                        if(k +1 < len && !delim[(unsigned char) str[k+1]]){
                            k++;
                        }else{
                            break;
                        }
                    }else if(delim[(unsigned char) str[k]]){
                        break;
                    }else{
                        k++;
                    }
            
                }

                if (!existeArroba) valido = false;

                if(valido){
                    fin = k;
                    tokens.push_back(str.substr(inicio, fin - inicio));
                    i = fin;
                    token_guardado = true;
                }
            }
            //ACRONIMOS
  
            if(!token_guardado && heuristicaAcronimos){
                bool existePunto = false;
                size_t k = fin;
                //cout << "comprobando acrnomicos" << endl;
                while(k < len){
                    if(str[k] == '.'){
                        if(k +1 < len && !delim[(unsigned char) str[k+1]]){ //el . DEBE ir seguido de un caracter no delimitador
                            existePunto = true;
                            k++;
                        }else{//si el . va seguido de un delimitador, termina ahi si hay otro punto y si no, simplemento no es un acronimo
                            break;
                        }
                    }else if(delim[(unsigned char) str[k]]){
                        break;
                    }else{
                        k++;
                    }
                }
                if(existePunto){
                    fin = k;
                    tokens.push_back(str.substr(inicio, fin - inicio));
                    i = fin;
                    token_guardado = true;
                }
            }

        }
        if (!token_guardado) { //tokenizado normal, hasta que encuentre cualquier delimitador
            while (fin < len && !delim[(unsigned char)str[fin]]) {
                
                fin++;
            }
            tokens.push_back(str.substr(inicio, fin - inicio));
            i = fin;
        }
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
    string resultado = "";
    memset(delim,false,256);
    for(unsigned char c : nuevoDelimiters){
        if(!delim[c]){
            resultado += c;
            delim[c] = true;
        }
    }
    delim[' '] = delim['\t'] = delim['\n'] = delim['\r'] = true;
    
    if(casosEspeciales){
        if(delim['.'] && delim[',']) this->heuristicaDecimales = true;
        if(delim['@']) this->heuristicaEmail = true;
        if(delim['.']) this->heuristicaAcronimos = true;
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

void Tokenizador::convertirMinuscAcentos(string &cadena) const{
    //un char normal esta en complemento a 1 va de -128 a 127.
    //el unsigned char va de 0 a 255,es necesario convertirlo
    //no se podria acceder a un array con indice negativo
    for(int i = 0; i < cadena.length(); i++){
        cadena[i] = NORMALIZAR[(unsigned char)cadena[i]];
    }
    
    cout << "normalizado: " << cadena << endl;
    return;
}




ostream& operator<<(ostream& os, const Tokenizador& t){
    os << "DELIMITADORES: " << t.delimiters << " TRATA CASOS ESPECIALES: " << t.casosEspeciales << " PASAR A MINUSCULAS Y SIN ACENTOS: " << t.pasarAminuscSinAcentos;
    return os;
}
