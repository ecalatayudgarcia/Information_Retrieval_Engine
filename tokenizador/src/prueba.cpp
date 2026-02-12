#include <iostream>
#include <string>
#include <list>
#include <sys/resource.h>
#include "tokenizador.h"

using namespace std;
double getcputime(void) {
        struct timeval tim;
        struct rusage ru;
        getrusage(RUSAGE_SELF, &ru);
        tim=ru.ru_utime;
        double t=(double)tim.tv_sec + (double)tim.tv_usec / 1000000.0;
        tim=ru.ru_stime;
        t+=(double)tim.tv_sec + (double)tim.tv_usec / 1000000.0;
        return t;
}

void imprimirListaSTL(const list<string>& cadena)
{
        list<string>::const_iterator itCadena;
        for(itCadena=cadena.begin();itCadena!=cadena.end();itCadena++)
        {
                cout << (*itCadena) << " ";
        }
        cout << endl;
}

int main() {
        long double aa=getcputime();

	list<string> lt1, lt2;
        {
                Tokenizador a("@.,&", true, false); 
                list<string> tokens; 

                a.Tokenizar("pal1 10.000,34 10,000.34 10.000.123.456.789.009,34 10,000,123,456,789,009.34 20.03 40,03 2005 10. 20, 10.0 20,0 La 20,12.456,7.8.9,", lt1);
                imprimirListaSTL(lt1);

                a.Tokenizar(".34 ,56", lt1);
                imprimirListaSTL(lt1);
                // La lista de tokens a devolver debería contener: "0.34 0,56"
                a.Tokenizar("pal1 10.35% 10,35% 23.000,3% 23,5$ 23.05$ 23,05$ 11.1$ 11.05$ 3.4% 4,3% 9$ 7% 9,56%@ 9,56% @", lt1);
                imprimirListaSTL(lt1);
        }
        {
                Tokenizador a("@.&", true, false); 

                a.Tokenizar("catedraTelefonicaUA@iuii.ua.es p1 p2", lt1);
                imprimirListaSTL(lt1);

                a.Tokenizar("catedraTelefonicaUA@@iuii.ua.es p1 p2", lt1);
                imprimirListaSTL(lt1);
                // La lista de tokens a devolver debería contener: "0.34 0,56"
                a.Tokenizar("pal1 @iuii.ua.es p1 p2", lt1);
                imprimirListaSTL(lt1);

                a.Tokenizar("cat@iuii.ua.es@cd", lt1);
	        imprimirListaSTL(lt1);
        }
        {
                Tokenizador a("@.&", true, false); 

                a.Tokenizar("U.S.A p1 e.g. p2. La", lt1);
                imprimirListaSTL(lt1);

                a.Tokenizar("U..S.A p1 e..g. p2. La", lt1);
                imprimirListaSTL(lt1);
                // La lista de tokens a devolver debería contener: "0.34 0,56"
                a.Tokenizar("U.S....A.BC.D ", lt1);
                imprimirListaSTL(lt1);
        }





        cout << "Ha tardado " << getcputime() - aa << " segundos" << endl;
        return 0;
}