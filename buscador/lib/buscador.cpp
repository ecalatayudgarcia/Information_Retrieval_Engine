#include "buscador.h"
#include <cmath>
#include <sys/stat.h>
#include <fstream>
#include <iomanip>
#include <string_view>
#include <cstdio>

ResultadoRI::ResultadoRI(const  double&  kvSimilitud,  const  long  int&  kidDoc, const int& np) 
{ 
  vSimilitud = kvSimilitud; 
  idDoc = kidDoc; 
  numPregunta = np; 
} 
 
double ResultadoRI::VSimilitud() const 
{ 
  return vSimilitud; 
} 
 
long int ResultadoRI::IdDoc() const 
{ 
  return idDoc; 
} 
 
bool ResultadoRI::operator< (const ResultadoRI& lhs) const 
{ 
  if(numPregunta == lhs.numPregunta) 
    return (vSimilitud < lhs.vSimilitud); 
  else 
    return (numPregunta > lhs.numPregunta); 
} 
 
ostream& operator<<(ostream &os, const ResultadoRI &res){ 
  os << res.vSimilitud << "\t\t" << res.idDoc << "\t" << res.numPregunta << endl; 
  return os; 
}


Buscador::Buscador(const string& directorioIndexacion, const int& f) : 
IndexadorHash(directorioIndexacion)
{
  formSimilitud = f;
  c = 2;  k1 = 1.2;  b = 0.75;
  int numDocs = this->getInformacionColeccionDocs().getNumDocs();
  this->docsPorId.resize(numDocs + 1,nullptr);

  for(auto& it : this->getIndiceDocs()){
    docsPorId[it.second.getId()] = &it.second;
  }
}

Buscador::Buscador(const Buscador& busc) : IndexadorHash(busc){
  formSimilitud = busc.formSimilitud; 
  c = busc.c;  k1 = busc.k1;  b = busc.b;
  
  //
  int numDocs = this->getInformacionColeccionDocs().getNumDocs();
  this->docsPorId.resize(numDocs + 1, nullptr);
  for(auto& it : this->getIndiceDocs()){
    docsPorId[it.second.getId()] = &it.second;
  }
  this->docsOrdenados = busc.docsOrdenados;
}

Buscador& Buscador::operator= (const Buscador& busc) 
{  
  if(this != &busc) {
      IndexadorHash::operator=(busc); 
      formSimilitud = busc.formSimilitud; 
      c = busc.c;  k1 = busc.k1;  b = busc.b;
      
      int numDocs = this->getInformacionColeccionDocs().getNumDocs();
      this->docsPorId.assign(numDocs + 1, nullptr); 
      for(auto& it : this->getIndiceDocs()){
        docsPorId[it.second.getId()] = &it.second;
      }
      this->docsOrdenados = busc.docsOrdenados;
  }
  return *this; 
}


Buscador::~Buscador(){ }


bool Buscador::Buscar(const int& numDocumentos){

  if(this->formSimilitud != 0 && this->formSimilitud != 1){return false;}
  string preg;
  InformacionPregunta infPreg;
  if(!this->DevuelvePregunta(preg) || !this->DevuelvePregunta(infPreg) || infPreg.getNumTotalPalSinParada() == 0){
    return false;
  }

  long int maxId = 0;
  for(auto& it : this->getIndiceDocs()) if(it.second.getId() > maxId) maxId = it.second.getId();
  this->docsPorId.assign(maxId + 1, nullptr);
  for(auto& it : this->getIndiceDocs()) docsPorId[it.second.getId()] = &it.second;

  this->docsOrdenados = priority_queue<ResultadoRI>();
  
  if(this->formSimilitud == 0){
    return buscarDFR(preg, numDocumentos, 0);
  }else if(this->formSimilitud == 1){
    return buscarBM25(preg, numDocumentos, 0);
  }

  return true;
}

bool Buscador::Buscar(const string& dirPreguntas, const int& numDocumentos, const int& numPregInicio, const int& numPregFin){

  if(this->formSimilitud != 0 && this->formSimilitud != 1){return false;}
  
  long int maxId = 0;
  for(auto& it : this->getIndiceDocs()) if(it.second.getId() > maxId) maxId = it.second.getId();
  this->docsPorId.assign(maxId + 1, nullptr);
  for(auto& it : this->getIndiceDocs()) docsPorId[it.second.getId()] = &it.second;

  this->docsOrdenados = priority_queue<ResultadoRI>();

  ifstream archivo;
  string filename; string pregunta;

  for(int i = numPregInicio; i <= numPregFin; i++){
    filename = dirPreguntas + "/" + to_string(i) + ".txt";
    
    archivo.open(filename.c_str());
    if(!archivo.is_open()){
      cerr << "ERROR: No se pudo abrir el fichero de pregunta: " << filename << endl;
      continue;
    }
 
    getline(archivo,pregunta);
    archivo.close();

    if(!this->IndexarPregunta(pregunta)){
      continue;
    }

    bool ok = false;
    if(this->formSimilitud == 0){
        ok = buscarDFR(pregunta, numDocumentos, i);
    }else if(this->formSimilitud == 1){
        ok = buscarBM25(pregunta, numDocumentos, i);
    }

    if(!ok){
      cerr << "ERROR: Fallo en la búsqueda de la pregunta: " << i << endl;
      return false;
    }

  }
    
  return true;
}

bool Buscador::buscarBM25(string& preg,const int nd,const int numpregunta){
 
  InformacionPregunta infPreg; 
  if(!this->DevuelvePregunta(infPreg)){
    return false;
  }
  const InfColeccionDocs infColDocs = this->getInformacionColeccionDocs();

  const double n = infPreg.getNumTotalPalSinParada();
  const double N = infColDocs.numDocs;
  double palSinPal = 0.0; double avg_d_l = 0.0;
  
  if(N > 0){
    palSinPal = infColDocs.numTotalPalSinParada;
    avg_d_l = palSinPal/N;
  }else{
    return false;
  }

  const unordered_map<string,InformacionTerminoPregunta>& indicePregunta = this->getIndicePregunta();
  unordered_map<int,double> similitudes;

  for(auto& termino : indicePregunta){ //Para cada TErmino de la pregunta

    InformacionTermino infoTermino;
    if(this->Devuelve(termino.first,infoTermino)){//Si el termino esta indexado
      double n_q_i = infoTermino.l_docs.size();
      for(auto& it : infoTermino.l_docs){

        const InfTermDoc infTermDoc = it.second;
        const InfDoc* infDoc = docsPorId[it.first];
        const double f_q_d = infTermDoc.ft;
        const double D = infDoc->numPalSinParada;

        // CALCULO DE IDF(Q,I)
        double denominador; double numerador;
        denominador = n_q_i + 0.5;
        numerador = N - n_q_i + 0.5;
        const double IDF_q_i = log2(numerador/denominador);

        //Segundo calculo
        denominador = f_q_d + k1 * (1-b+b*(D/avg_d_l));
        numerador = f_q_d * (k1 +1);

        similitudes[it.first] += (IDF_q_i * (numerador/denominador));
      }
    }
  }

  for(auto& it : similitudes){
    ResultadoRI r(it.second, it.first, numpregunta);
    this->docsOrdenados.push(r);
  }

  return true;
}

bool Buscador::buscarDFR(string& preg,const int n,const int numpregunta){
  InformacionPregunta infPreg; 
  if(!this->DevuelvePregunta(infPreg)){
    return false;
  }
  const InfColeccionDocs infColDocs = this->getInformacionColeccionDocs();

  const double k = infPreg.getNumTotalPalSinParada();
  const double N = infColDocs.numDocs;
  double palSinPal = 0.0; double avg_l_d = 0.0;
  if(N > 0){
    palSinPal = infColDocs.numTotalPalSinParada;
    avg_l_d = palSinPal/N;
  }else{
    return false;
  }

  if(k==0) return true;

  const unordered_map<string,InformacionTerminoPregunta>& indicePregunta = this->getIndicePregunta();
  vector<double> similitudes(this->docsPorId.size(), 0.0);

  for(auto& termino : indicePregunta){ //Para cada TErmino de la pregunta
 
    InformacionTerminoPregunta infoTermPreg = termino.second;
    double f_t_q = infoTermPreg.ft;
    double w_i_q = f_t_q/k;

    const InformacionTermino* infoTermino = this->Devuelve(termino.first);
    if(infoTermino != nullptr){//Si el termino esta indexado
      double f_t = infoTermino->ftc;
      double n_t = infoTermino->l_docs.size();
      double lambda_t = f_t/N;

      for(auto& it : infoTermino->l_docs){
        const InfTermDoc& infTermDoc = it.second;
        const InfDoc* infDoc = docsPorId[it.first];
        double l_d = infDoc->numPalSinParada;
        double f_t_d = infTermDoc.ft;

        //calculo de ftd*
        double temp = 1 + ((c * avg_l_d)/l_d);
        double f_t_d_star = f_t_d * log2(temp);

        temp = log2(1 + lambda_t);
        double temp2 = f_t_d_star * log2((1+lambda_t)/lambda_t);
        temp = temp + temp2;
        temp2 = (f_t + 1)/(n_t * (f_t_d_star + 1));
        double w_i_d = temp * temp2;
        
        similitudes[it.first] += (w_i_q * w_i_d);
      }
    }
  }
  
  for(int i = 0; i < similitudes.size(); i++){
    if(similitudes[i] > 0.0){
      ResultadoRI r(similitudes[i], i, numpregunta);
      this->docsOrdenados.push(r);

    }
  }

  return true;
}

void Buscador::ImprimirResultadoBusqueda(const int& numDocumentos) const {

    priority_queue<ResultadoRI> colaLocal = this->docsOrdenados;
    if (colaLocal.empty()) {
        return;
    }
  
    const unordered_map<string, InfDoc>& refIndiceDocs = this->getIndiceDocs();
    
    // 1. Mapa de punteros. 0 copias de cadenas de texto.
    unordered_map<long int, const string*> idARuta;
    idARuta.reserve(refIndiceDocs.size());
    for (const auto& par : refIndiceDocs) {
        idARuta[par.second.getId()] = &par.first;
    }

    int limite = (numDocumentos < 0) ? 99999 : numDocumentos;
    // Si la cola tiene menos de 800, imprimimos el tamaño de la cola
    int iteracionesReales = min((int)colaLocal.size(), limite);
    
    // 2. Buffer masivo pre-reservado. 
    // Asumimos ~150 bytes máximos por línea. 0 reasignaciones de memoria.
    string salidaFinal;
    salidaFinal.reserve(iteracionesReales * 150); 
    
    // Caching de valores estáticos fuera del bucle
    const char* literalFormulaC = (this->formSimilitud == 0) ? "DFR" : "BM25";
    const char* preguntaC = this->pregunta.c_str();
    const char* conjuntoC = "ConjuntoDePreguntas";
   
    int preguntaActual = -1; 
    int posicion = 0;
    
    // Buffer temporal en el stack para formatear cada línea muy rápido
    char bufferLinea[256]; 

    while (!colaLocal.empty() && posicion < limite) {
        const ResultadoRI& res = colaLocal.top();
        
        if (res.numPregunta != preguntaActual) {
            preguntaActual = res.numPregunta;
            posicion = 0;
        }
        
        // 3. String View: Punteros deslizantes, 0 asignaciones dinámicas
        std::string_view ruta(*idARuta[res.IdDoc()]);
        
        size_t posBarra = ruta.find_last_of("/\\");
        if (posBarra != std::string_view::npos) {
            ruta.remove_prefix(posBarra + 1);
        }
        
        size_t posPunto = ruta.find_last_of(".");
        if (posPunto != std::string_view::npos) {
            ruta.remove_suffix(ruta.size() - posPunto);
        }

        const char* strPreguntaC = (res.numPregunta == 0) ? preguntaC : conjuntoC;

        // 4. Formateo C-style directamente al buffer del stack
        // Nota: %.*s imprime un string_view correctamente usando su tamaño
        int escritos = snprintf(bufferLinea, sizeof(bufferLinea), 
                                "%d %s %.*s %d %.6f %s\n", 
                                res.numPregunta, 
                                literalFormulaC, 
                                static_cast<int>(ruta.size()), ruta.data(), 
                                posicion, 
                                res.VSimilitud(), 
                                strPreguntaC);
        
        // Copia de bloque directo desde el stack al heap pre-reservado
        if (escritos > 0) {
            salidaFinal.append(bufferLinea, escritos);
        }
        
        posicion++;
        colaLocal.pop();
    }
    
    // 5. Una sola llamada de sistema I/O bruta saltándose las abstracciones de streams
    std::cout.write(salidaFinal.data(), salidaFinal.size());
    std::cout << std::flush;
}


bool Buscador::ImprimirResultadoBusqueda(const int& numDocumentos, const string& nombreFichero) const {
    ofstream f(nombreFichero.c_str());
    if(!f.is_open()){
      return false;
    }

    priority_queue<ResultadoRI> colaLocal = this->docsOrdenados;
    if (colaLocal.empty()) {
      f.close();  
      return true;
    }
  
    unordered_map<long int, string> idAString;
    const unordered_map<string, InfDoc>& refIndiceDocs = this->getIndiceDocs();
    //para sacar el nombre de los documentos

    idAString.reserve(refIndiceDocs.size());
    //Este bucle para cada documento de la coleccion le quita la ruta del nombre y lo asocia con su ID 
    for (const auto& par : refIndiceDocs) {
        string rutaCompleta = par.first;
        
        // Aislar el nombre del archivo de la ruta
        size_t posBarra = rutaCompleta.find_last_of("/\\");
        string nombreArchivo = (posBarra == string::npos) ? rutaCompleta : rutaCompleta.substr(posBarra + 1);
        
        size_t posPunto = nombreArchivo.find_last_of(".");
        if (posPunto != string::npos) {
            nombreArchivo = nombreArchivo.substr(0, posPunto);
        }
        
        idAString[par.second.getId()] = nombreArchivo;
    }

    //locale "C" pra decimales con .
    f.imbue(std::locale("C"));
    string literalFormula = (this->formSimilitud == 0) ? "DFR" : "BM25";
    f << setprecision(6);
   
    int preguntaActual = -1; 
    int posicion = 0;
    int limite = (numDocumentos < 0) ? 99999 : numDocumentos;

    while (!colaLocal.empty()) {
        const ResultadoRI& res = colaLocal.top();
        
        //Si detectamos un cambio de pregunta en la cola reiniciamos el contador 
        if (res.numPregunta != preguntaActual) {
            preguntaActual = res.numPregunta;
            posicion = 0;
        }
        
        if (posicion < limite) {
            string strPregunta = (res.numPregunta == 0) ? this->pregunta : "ConjuntoDePreguntas";
            string nombreDocLimpio = idAString[res.IdDoc()];

            f << res.numPregunta << " " 
                  << literalFormula << " " 
                  << nombreDocLimpio << " " 
                  << posicion << " " 
                  << res.VSimilitud() << " " 
                  << strPregunta << "\n";

            posicion++;
        }
        
        
        colaLocal.pop(); // Avanzamos al siguiente
    }
    f.close();
    return true;
}


int Buscador::DevolverFormulaSimilitud() const{return this->formSimilitud;}
    // Devuelve el valor del campo privado "formSimilitud"

bool Buscador::CambiarFormulaSimilitud(const int& f){
  if(f == 0 || f == 1){
    this->formSimilitud = f;
    return true;
  }else{
    return false;
  }
}
    // Cambia el valor de "formSimilitud" a "f" si contiene un valor correcto (f == 0 || f == 1);
    // Devolverá false si "f" no contiene un valor correcto, en cuyo caso no cambiaría el valor anterior de "formSimilitud"

void Buscador::CambiarParametrosDFR(const double& kc){this->c = kc; return;}
    // Cambia el valor de "c = kc"

double Buscador::DevolverParametrosDFR() const{return this->c;}
    // Devuelve el valor de "c"

void Buscador::CambiarParametrosBM25(const double& kk1, const double& kb){
  this->k1 = kk1; this->b = kb; return;
}
    // Cambia el valor de "k1 = kk1; b = kb;"

void Buscador::DevolverParametrosBM25(double& kk1, double& kb) const{kk1 = this->k1; kb = this->b;return;}
// Devuelve el valor de "k1" y "b"

/*
sudo perf record -g -- ./tiempo
sudo perf report --stdio -g > reporte_rendimiento.txt

valgrind --tool=massif ./tiempo
ms_print massif.out.XXXX > reporte_memoria.txt
*/