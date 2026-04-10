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
    
    // 32-64: Espacio, puntuaci�n y n�meros (se mantienen igual)
    ' ','!','"','#','$','%','&','\'','(',')','*','+',',','-','.','/',
    '0','1','2','3','4','5','6','7','8','9',':',';','<','=','>','?','@',
    
    // 65-90: MAY�SCULAS A-Z -> min�sculas a-z
    'a','b','c','d','e','f','g','h','i','j','k','l','m','n','o','p','q','r','s','t','u','v','w','x','y','z',
    
    // 91-126: S�mbolos [ \ ] ^ _ ` y min�sculas a-z (se mantienen igual)
    '[','\\',']','^','_','`',
    'a','b','c','d','e','f','g','h','i','j','k','l','m','n','o','p','q','r','s','t','u','v','w','x','y','z',
    '{','|','}','~',127,
    
    // 128-191: Caracteres extendidos ISO-8859-1 (se mantienen igual)
    128,129,130,131,132,133,134,135,136,137,138,139,140,141,142,143,
    144,145,146,147,148,149,150,151,152,153,154,155,156,157,158,159,
    160,161,162,163,164,165,166,167,168,169,170,171,172,173,174,175,
    176,177,178,179,180,181,182,183,184,185,186,187,188,189,190,191,
    
    // 192-223: MAY�SCULAS ACENTUADAS -> min�sculas sin acento
    // � � � � � � � � � � � � � � � � � � � � � � � � � � � � � � � �
    'a','a','a','a','a','a','a','c','e','e','e','e','i','i','i','i',
    'd',241,'o','o','o','o','o',215,'o','u','u','u','u','y','t','s',
    
    // 224-255: min�sculas acentuadas -> min�sculas sin acento
    // � � � � � � � � � � � � � � � � � � � � � � � � � � � � � � � �
    'a','a','a','a','a','a','a','c','e','e','e','e','i','i','i','i',
    'd',241,'o','o','o','o','o',247,'o','u','u','u','u','y','t','y'
};


Tokenizador::Tokenizador(const string& delimitadoresPalabra, const bool& kcasosEspeciales, const bool& minuscSinAcentos){
    
    
    this->casosEspeciales = kcasosEspeciales;
    this->pasarAminuscSinAcentos = minuscSinAcentos;
    heuristicaDecimales = false;
    heuristicaEmail = false;
    heuristicaAcronimos = false;
    heuristicaMultipalabras = false;
    DelimitadoresPalabra(delimitadoresPalabra);
}

Tokenizador::Tokenizador(const Tokenizador& otro){
    
    this->casosEspeciales = otro.casosEspeciales;
    this->pasarAminuscSinAcentos = otro.pasarAminuscSinAcentos;
    heuristicaDecimales = false;
    heuristicaEmail = false;
    heuristicaAcronimos = false;
    heuristicaMultipalabras = false;
    DelimitadoresPalabra(otro.delimiters);
}

Tokenizador::Tokenizador(){
    
    this->casosEspeciales = true;
    this->pasarAminuscSinAcentos = false;
    heuristicaDecimales = false;
    heuristicaEmail = false;
    heuristicaAcronimos = false;
    heuristicaMultipalabras = false;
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
        this->heuristicaDecimales = otro.heuristicaDecimales;
        this->heuristicaEmail = otro.heuristicaEmail;
        this->heuristicaAcronimos = otro.heuristicaAcronimos;
        this->heuristicaMultipalabras = otro.heuristicaMultipalabras;
    }
    return *this;
}


void Tokenizador::Tokenizar(const string& cadenaEntrada, list<string>& tokens) const {
    tokens.clear();
    const string *str_ptr = &cadenaEntrada; 
    string cadena_normalizada;

    if (pasarAminuscSinAcentos) {
        cadena_normalizada = cadenaEntrada;
        convertirMinuscAcentos(cadena_normalizada);
        str_ptr = &cadena_normalizada;
    }
    const string& str = *str_ptr;
    const size_t len = str.size();
    size_t i = 0;

    while (i < len) {
        bool empiezaPorComa = false;

        //equivalente al first_not_of:
        if(casosEspeciales && heuristicaDecimales){
            while(i < len && delim[(unsigned char)str[i]]){
                if(str[i] == '.' || str[i] == ','){
                    if(i + 1 < len && isdigit(str[i+1])){
                        empiezaPorComa = true;
                        break;
                    }
                }
                i++;
            }
        } else {
            while(i < len && delim[(unsigned char)str[i]]) i++;
        }

        if(i >= len) break;
        size_t inicio = i;
        size_t fin = i;
        bool token_guardado = false;
        
        if (casosEspeciales) {
            bool http = false,https = false,ftp = false;
            if(i + 5 <= len && str[i]=='h' && str[i+1]=='t' && str[i+2]=='t' && str[i+3]=='p' && str[i+4]==':'){
                http = true;
            }else if(i + 6 <= len && str[i]=='h' && str[i+1]=='t' && str[i+2]=='t' && str[i+3]=='p' && str[i+4]=='s' && str[i+5]==':'){
                https = true;
            }else if(i + 4 <= len && str[i]=='f' && str[i+1]=='t' && str[i+2]=='p' && str[i+3]==':'){
                ftp = true;
            }

            //URL
            if (http || ftp || https) {
                
                int offset = 0;
                
                if(http) offset =5;
                else if(https )offset = 6;
                else if(ftp)offset = 4;
                size_t k = fin + offset;
                bool valido = false;
                if (k < len) {
                    char c = str[k]; //QUE HAY DESPUES DE LOS :
                    //Tiene que haber cualquier caracter o delimitador especial, cualquier delimitador no especial no seria url valida
                    bool es_especial_url = (c == '_' || c == ':' || c == '/' || c == '.' || c == '?' ||
                                            c == '&' || c == '-' || c == '=' || c == '#' || c == '@');
                    
                    // Es v�lido si es un caracter de URL, o si es una letra/n�mero (no delimitador)
                    if (es_especial_url || !delim[(unsigned char)c]) {
                        valido = true;
                    }
                }
                if(valido){
                    while(k < len){
                        if(str[k] == '_' || str[k] == ':' || str[k] == '/' || str[k] == '.' || str[k] == '?'
                        || str[k] == '&' || str[k] == '-' || str[k] == '=' || str[k] == '#' || str[k] == '@'){
                            k++;
                        }else if(delim[(unsigned char) str[k]]){
                            break;
                        }else{
                            k++;
                        }
                    }
                    fin = k;
                    tokens.push_back(str.substr(inicio, fin - inicio));
                    i = fin;
                    token_guardado = true;
                }
                
            
            }

            //NUMEROS DECIMALES
            if(!token_guardado && heuristicaDecimales && (empiezaPorComa || isdigit(str[i])) ){ 
               
                //EL NUMERO TERMINA SI hay ' ', cualquier separador, ./, seguido de ' ',  %$ seguido de ' '
                bool valido = true;
                bool existePuntoComa = false;
                if(empiezaPorComa) existePuntoComa = true;
                size_t k = fin;
                //bucle que encuentra el final del numero con las condiciones anteriores
                while(k < len){
                    //cout << "procesando: " << str[fin] << endl;
                    if(isdigit(str[k])){
                        k ++; //mientras sea digito el numero sigue
                    }else if( str[k] == '.' || str[k] == ',' ){
                        if (k + 1 < len && isdigit(str[k+1])){
                            existePuntoComa = true;
                            k++;
                        }else if(k + 1 < len && !delim[(unsigned char) str[k+1]] && !isdigit(str[k+1])){
                            valido = false;
                            break;
                        }else{
                            break;
                        }
                    }else if(str[k] == '%' || str[k] == '$'){
                        if (k + 1 < len && str[k+1] == ' '){
                            break;
                        }else{
                            valido = false;
                            break;
                        }   
                    }else if( delim[(unsigned char)str[k]]){
                        //entra aqui si es ' ' o cualquier delimitador, en cuyo caso acaba el numero directamente
                        break;
                    }else{
                        //si es CUALQUIER OTRA COSA (como una fecha) no es un caso especial
                        valido = false;
                        break;
                    }
                }
                //si es SOLo ,X se a�ade 0 delante (inicio no se habria desplazado a la izquierda)
                if (valido && existePuntoComa){
                    fin = k;
                    if(empiezaPorComa){
                        string token = '0' + str.substr(inicio, fin - inicio);
                        tokens.push_back(token);
                    }else{
                        tokens.push_back(str.substr(inicio, fin - inicio));
                    }
                    i = fin;
                    token_guardado = true;

                }else if(empiezaPorComa){
                    inicio++;
                    fin = inicio;
                }

            } 
            //EMAIL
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
                        if(existeArroba){
                            if(k +1 < len && !delim[(unsigned char) str[k+1]]){
                                k++;
                            }else{
                                break;
                            }
                        }else{
                            valido = false;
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

            //MULTIPALABRAS
            if(!token_guardado && heuristicaMultipalabras){
               
                bool existeGuion = false;
                size_t k = fin;
                while(k < len){
                    if(str[k] == '-'){
                        if(k +1 < len && !delim[(unsigned char) str[k+1]]){ 
                            existeGuion = true;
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
                if(existeGuion){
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
    f.open(NomFichSal.c_str()); 
    
    char buf_in[65536], buf_out[65536];
    i.rdbuf()->pubsetbuf(buf_in, 65536);
    f.rdbuf()->pubsetbuf(buf_out, 65536);
    if(!i){ 
        cerr << "ERROR: No existe el archivo: " << NomFichEntr << endl; 
        return false; 
    } 
    else{ 
        while(getline(i, cadena)){ 
            if(cadena.length()!=0){ 
                Tokenizar(cadena, tokens); // Tokeniza en lista temporal
                for(string token : tokens) {   
                    f << token << '\n'; 
                }
            } 
        } 
    }   
    i.close(); 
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
            
            // PRIMERO: verificar si la l�nea no est� vac�a
            if(archivo.length() == 0){
                continue;
            }
            
            // SEGUNDO: hacer stat() y verificar el resultado
            err = stat(archivo.c_str(), &dir);
            
            // TERCERO: solo usar dir.st_mode si stat() tuvo �xito
            if(err != 0){
                cerr << "ERROR: No existe el archivo: " << archivo << endl;
                todos = false;
            }
            else if(S_ISDIR(dir.st_mode)){
                cerr << "ERROR: Es un directorio: " << archivo << endl;
                todos = false;
            }
            else{
                resultado = TokenizarOpt(archivo);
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
    if(casosEspeciales){
         delim[' '] = delim['\t'] = delim['\n'] = delim['\r'] = true;
    }
   
    (delim['.'] && delim[','])? this->heuristicaDecimales = true: this->heuristicaDecimales = false;
    (delim['@'])? this->heuristicaEmail = true : this->heuristicaEmail = false;
    (delim['.'])? this->heuristicaAcronimos = true : this->heuristicaAcronimos = false;
    (delim['-'])? this->heuristicaMultipalabras = true : this->heuristicaMultipalabras = false;
    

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
    if(casosEspeciales){
        delim[' '] = delim['\t'] = delim['\n'] = delim['\r'] = true;
    }else{
        delim[' '] = delim['\t'] = delim['\n'] = delim['\r'] = false;
    }
} 

bool Tokenizador::CasosEspeciales () const{
    return this->casosEspeciales;
}

void Tokenizador::PasarAminuscSinAcentos (const bool& nuevoPasarAminuscSinAcentos){
    this->pasarAminuscSinAcentos = nuevoPasarAminuscSinAcentos;
}
bool Tokenizador::PasarAminuscSinAcentos () const{
    return this->pasarAminuscSinAcentos;
}

void Tokenizador::convertirMinuscAcentos(string &cadena) const {
    if (cadena.empty()) return;

    //evitar pasar por string::operator[]
    //mejor usar punteros crudos
    char* p = &cadena[0]; 
    size_t len = cadena.length();
    size_t i = 0;

    //ESTO AHORRA COMPARACIONES DE I < LEN
    for(; i + 7 < len; i += 8){
        p[i]   = NORMALIZAR[(unsigned char)p[i]];
        p[i+1] = NORMALIZAR[(unsigned char)p[i+1]];
        p[i+2] = NORMALIZAR[(unsigned char)p[i+2]];
        p[i+3] = NORMALIZAR[(unsigned char)p[i+3]];
        p[i+4] = NORMALIZAR[(unsigned char)p[i+4]];
        p[i+5] = NORMALIZAR[(unsigned char)p[i+5]];
        p[i+6] = NORMALIZAR[(unsigned char)p[i+6]];
        p[i+7] = NORMALIZAR[(unsigned char)p[i+7]];
    }
    
    // RESTO
    for(; i < len; ++i){
        p[i] = NORMALIZAR[(unsigned char)p[i]];
    }
}



ostream& operator<<(ostream& os, const Tokenizador& t){
    os << "DELIMITADORES: " << t.delimiters << " TRATA CASOS ESPECIALES: " << t.casosEspeciales << " PASAR A MINUSCULAS Y SIN ACENTOS: " << t.pasarAminuscSinAcentos;
    return os;
}


bool Tokenizador::TokenizarOpt (const string& NomFichEntr, const string& NomFichSal) const{ 
    ifstream i; 
    ofstream f; 
    
    thread_local string cadena; 
    if(cadena.capacity() < 4096) cadena.reserve(4096);
    cadena.clear(); // Vaciamos por si qued� texto de un archivo anterior

    thread_local char buf_in[65536];
    thread_local char buf_out[65536];

    // ASIGNAR ARCHIVO A CADA BUFFER
    i.rdbuf()->pubsetbuf(buf_in, 65536);
    f.rdbuf()->pubsetbuf(buf_out, 65536);

    i.open(NomFichEntr.c_str());
    f.open(NomFichSal.c_str());

    if(!i){ 
        cerr << "ERROR: No existe el archivo: " << NomFichEntr << endl; 
        return false; 
    } 
    else{ 
        while(getline(i, cadena)){ 
            if(cadena.length()!=0){ 
                TokenizarOpt(cadena, f); // Tokeniza en lista temporal
            } 
        } 
    }   
    i.close(); 
    f.close(); 

    return true; 
}

bool Tokenizador::TokenizarOpt (const string & i) const{
    thread_local string nomsalida;
    nomsalida = i;
    nomsalida += ".tk";
    return TokenizarOpt(i,nomsalida);
}

void Tokenizador::TokenizarOpt(const string& cadenaEntrada, ofstream& f) const {
    const string *str_ptr = &cadenaEntrada; 
    thread_local string cadena_normalizada; //CAMBIO QUE BAJA A LA MITAD EL TOTAL DE BYTES ALOCATED
    //thread_local HACE QUE EL BUFFER EN EL QUE VA ESTA STRING SEA EL MISMO EN TODAS LAS LLAMADAS; COMO SE SOBREESCRIBE
    //NO AFECTA AL FUNCIONAMIENTO
    thread_local char buf_salida[131072];
    size_t pos_buf = 0;
    if (pasarAminuscSinAcentos) {
        cadena_normalizada = cadenaEntrada;
        convertirMinuscAcentos(cadena_normalizada);
        str_ptr = &cadena_normalizada;
    }
    const char* str = str_ptr->data();
    const size_t len = str_ptr->size();
    size_t i = 0;

    while (i < len) {
        bool empiezaPorComa = false;

        //equivalente al first_not_of:
        if(casosEspeciales && heuristicaDecimales){
            while(i < len && delim[(unsigned char)str[i]]){
                if(str[i] == '.' || str[i] == ','){
                    if(i + 1 < len && (str[i+1] >= '0' && str[i+1] <= '9')){ //antiguo isdigit
                        empiezaPorComa = true;
                        break;
                    }
                }
                i++;
            }
        } else {
            while(i < len && delim[(unsigned char)str[i]]) i++;
        }

        if(i >= len) break;
        size_t inicio = i;
        size_t fin = i;
        bool token_guardado = false;
        
        if (casosEspeciales) {
            bool http = false, https = false, ftp = false;
            char primera_letra = str[i];
            if (primera_letra == 'h' || primera_letra == 'f') {
                if(i + 5 <= len && str[i]=='h' && str[i+1]=='t' && str[i+2]=='t' && str[i+3]=='p' && str[i+4]==':'){
                    http = true;
                }else if(i + 6 <= len && str[i]=='h' && str[i+1]=='t' && str[i+2]=='t' && str[i+3]=='p' && str[i+4]=='s' && str[i+5]==':'){
                    https = true;
                }else if(i + 4 <= len && str[i]=='f' && str[i+1]=='t' && str[i+2]=='p' && str[i+3]==':'){
                    ftp = true;
                }
            }
            //URL
            if (http || ftp || https) {
                
                int offset = 0;
                
                if(http) offset =5;
                else if(https )offset = 6;
                else if(ftp)offset = 4;
                size_t k = fin + offset;
                bool valido = false;
                if (k < len) {
                    char c = str[k]; //QUE HAY DESPUES DE LOS :
                    //Tiene que haber cualquier caracter o delimitador especial, cualquier delimitador no especial no seria url valida
                    bool es_especial_url = (c == '_' || c == ':' || c == '/' || c == '.' || c == '?' ||
                                            c == '&' || c == '-' || c == '=' || c == '#' || c == '@');
                    
                    // Es v�lido si es un caracter de URL, o si es una letra/n�mero (no delimitador)
                    if (es_especial_url || !delim[(unsigned char)c]) {
                        valido = true;
                    }
                }
                if(valido){
                    while(k < len){
                        if(str[k] == '_' || str[k] == ':' || str[k] == '/' || str[k] == '.' || str[k] == '?'
                        || str[k] == '&' || str[k] == '-' || str[k] == '=' || str[k] == '#' || str[k] == '@'){
                            k++;
                        }else if(delim[(unsigned char) str[k]]){
                            break;
                        }else{
                            k++;
                        }
                    }
                    fin = k;
                    size_t tam_token = fin - inicio;
                    //vaciar el bufer si esta lleno
                    if (pos_buf + tam_token + 2 >= sizeof(buf_salida)) {
                        f.write(buf_salida, pos_buf);
                        pos_buf = 0;
                    }
                    //meter token al buffer
                    memcpy(buf_salida + pos_buf, str + inicio, tam_token);
                    pos_buf += tam_token;; 
                    buf_salida[pos_buf++] = '\n'; 

                    i = fin;
                    token_guardado = true;
                }
            }

            //NUMEROS DECIMALES
            if(!token_guardado && heuristicaDecimales && (empiezaPorComa || (str[i] >= '0' && str[i] <= '9')) ){
               
                //EL NUMERO TERMINA SI hay ' ', cualquier separador, ./, seguido de ' ',  %$ seguido de ' '
                bool valido = true;
                bool existePuntoComa = false;
                if(empiezaPorComa) existePuntoComa = true;
                size_t k = fin;
                //bucle que encuentra el final del numero con las condiciones anteriores
                while(k < len){
                    //cout << "procesando: " << str[fin] << endl;
                    if((str[k] >= '0' && str[k] <= '9')){
                        k ++; //mientras sea digito el numero sigue
                    }else if( str[k] == '.' || str[k] == ',' ){
                        if (k + 1 < len && (str[k+1] >= '0' && str[k+1] <= '9')){ //si hay ., y despues digito, el numero sigue
                            existePuntoComa = true;
                            k++;
                        }else if(k + 1 < len && !delim[(unsigned char) str[k+1]] && !isdigit(str[k+1])){ //si hay ., y despues hay algo no delimitador ni digito no es un numero
                            valido = false;
                            break;
                        }else{
                            break;
                        }
                    }else if(str[k] == '%' || str[k] == '$'){
                        if (k + 1 < len && str[k+1] == ' '){
                            break;
                        }else{
                            valido = false;
                            break;
                        }   
                    }else if( delim[(unsigned char)str[k]]){
                        //entra aqui si es ' ' o cualquier delimitador, en cuyo caso acaba el numero directamente
                        break;
                    }else{
                        //si es CUALQUIER OTRA COSA (como una fecha) no es un caso especial
                        valido = false;
                        break;
                    }
                }
                //si es SOLo ,X se a�ade 0 delante (inicio no se habria desplazado a la izquierda)
                if (valido && existePuntoComa){
                    fin = k;
                    if(empiezaPorComa){

                        size_t tam_token = fin - inicio;
                        if (pos_buf + tam_token + 2 >= sizeof(buf_salida)) {
                            f.write(buf_salida, pos_buf); // Vaciamos al disco
                            pos_buf = 0;                  // Reseteamos la posici�n
                        }
                        buf_salida[pos_buf++] = '0';
                        memcpy(buf_salida + pos_buf, str + inicio, tam_token);
                        pos_buf += tam_token;; 
                        buf_salida[pos_buf++] = '\n';

                    }else{
                        size_t tam_token = fin - inicio;
                        //vaciar el bufer si esta lleno
                        if (pos_buf + tam_token + 2 >= sizeof(buf_salida)) {
                            f.write(buf_salida, pos_buf);
                            pos_buf = 0;
                        }
                        //meter token al buffer
                        memcpy(buf_salida + pos_buf, str + inicio, tam_token);
                        pos_buf += tam_token;; 
                        buf_salida[pos_buf++] = '\n'; 
                    }
                    i = fin;
                    token_guardado = true;

                }else if(empiezaPorComa){
                    inicio++;
                    fin = inicio;
                }

            } 
            //ESTE BLOQUE BUSCA UN DELIMITADOR SIGUIENTE; COMPRUEBA SI PUEDE SER EMAIL; ACRONIMO O MULTIPALABRA; PARA QUE SI NO LO ES; NO SIGA COMPROBANDO INUTILMENTE
            //ESTO DUPLICA CODIGO DE GUARDADO NORMAL
            if (!token_guardado) {
                size_t scan_k = fin;
                while(scan_k < len && !delim[(unsigned char)str[scan_k]]) {
                    scan_k++;
                }
                char del = (scan_k < len) ? str[scan_k] : 0;
                //SI NO ES UN DELIMITADOR ESPECIAL DE LOS SIGUIENTES CASOS
                if (del != '@' && del != '.' && del != '-' && del != '_') {
                    // es una palabra normal
                    fin = scan_k;
                    size_t tam_token = fin - inicio;
                    
                    if (tam_token > 0) {
                        if (tam_token + 2 >= sizeof(buf_salida)) { 
                            if (pos_buf > 0) { f.write(buf_salida, pos_buf); pos_buf = 0; }
                            f.write(str + inicio, tam_token); f.put('\n');
                        } else {
                            if (pos_buf + tam_token + 2 >= sizeof(buf_salida)) {
                                f.write(buf_salida, pos_buf); pos_buf = 0;
                            }
                            memcpy(buf_salida + pos_buf, str + inicio, tam_token);
                            pos_buf += tam_token;
                            buf_salida[pos_buf++] = '\n'; 
                        }
                        i = fin;
                    } else {
                        i++;
                    }
                    token_guardado = true; 
                }
            }

            //EMAIL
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
                        if(existeArroba){
                            if(k +1 < len && !delim[(unsigned char) str[k+1]]){
                                k++;
                            }else{
                                break;
                            }
                        }else{
                            valido = false;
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
                    size_t tam_token = fin - inicio;
                    //vaciar el bufer si esta lleno
                    if (pos_buf + tam_token + 2 >= sizeof(buf_salida)) {
                        f.write(buf_salida, pos_buf);
                        pos_buf = 0;
                    }
                    //meter token al buffer
                    memcpy(buf_salida + pos_buf, str + inicio, tam_token);
                    pos_buf += tam_token;; 
                    buf_salida[pos_buf++] = '\n';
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
                    size_t tam_token = fin - inicio;
                    //vaciar el bufer si esta lleno
                    if (pos_buf + tam_token + 2 >= sizeof(buf_salida)) {
                        f.write(buf_salida, pos_buf);
                        pos_buf = 0;
                    }
                    //meter token al buffer
                    memcpy(buf_salida + pos_buf, str + inicio, tam_token);
                    pos_buf += tam_token;; 
                    buf_salida[pos_buf++] = '\n';
                    i = fin;
                    token_guardado = true;
                }
            }

            //MULTIPALABRAS
            if(!token_guardado && heuristicaMultipalabras){
               
                bool existeGuion = false;
                size_t k = fin;
                while(k < len){
                    if(str[k] == '-'){
                        if(k +1 < len && !delim[(unsigned char) str[k+1]]){ 
                            existeGuion = true;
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
                if(existeGuion){
                    fin = k;
                    size_t tam_token = fin - inicio;
                    //vaciar el bufer si esta lleno
                    if (pos_buf + tam_token + 2 >= sizeof(buf_salida)) {
                        f.write(buf_salida, pos_buf);
                        pos_buf = 0;
                    }
                    //meter token al buffer
                    memcpy(buf_salida + pos_buf, str + inicio, tam_token);
                    pos_buf += tam_token;; 
                    buf_salida[pos_buf++] = '\n';
                    i = fin;
                    token_guardado = true;
                }
            }

        }
        if (!token_guardado) { //tokenizado normal, hasta que encuentre cualquier delimitador
            while (fin < len && !delim[(unsigned char)str[fin]]) {
                fin++;
            }
            
            size_t tam_token = fin - inicio;
          
            if (tam_token > 0) {
                if (tam_token + 2 >= sizeof(buf_salida)) { 
                    // Caso muy raro en el que el token sea mas grande que el buffer
                    if (pos_buf > 0) {
                        f.write(buf_salida, pos_buf);
                        pos_buf = 0;
                    }
                    f.write(str + inicio, tam_token);
                    f.put('\n');
                } 
                else {
                    // Comportamiento normal
                    if (pos_buf + tam_token + 2 >= sizeof(buf_salida)) {
                        f.write(buf_salida, pos_buf);
                        pos_buf = 0;
                    }
                    memcpy(buf_salida + pos_buf, str + inicio, tam_token);
                    pos_buf += tam_token;
                    buf_salida[pos_buf++] = '\n'; 
                }
                
                i = fin; 
            } 
            else {
                i++; // Si el tama�o es 0 (ej. atascado en un delimitador), forzamos a saltarlo
            }
        }
    } // <-- Cierre del while (i < len)

    // VOLCAR EL BUFFER EN EL ARCHIVO AL FINAL DEL METODO
    if (pos_buf > 0) {
        f.write(buf_salida, pos_buf);
    }
}