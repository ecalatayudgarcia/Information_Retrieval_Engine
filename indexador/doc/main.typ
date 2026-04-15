
#import "@preview/algo:0.3.6": algo, i, d, comment, code

#set text(
    font: "New Computer Modern", 
    size: 12pt, lang:"es",
  )
#set page(paper: "a4", 
    numbering: "1",
    header: grid(
      columns: (1fr, 1fr),
      align(left)[_Enrique Calatayud García_],
      align(right)[Indexador]
    ),
    margin: (top: 3cm, bottom: 3cm, x: 3cm )
  )

#set par(justify: true, leading: 0.52em)
#show raw: set text(font: "New Computer Modern Mono", size: 11pt)

#v(1cm)
#rect(
  width: 100%,
  inset: 2em,
  stroke: 0.5pt + gray, 
  radius: 3pt,          
  fill: rgb("#f8f9fa")  
)[
  #align(center)[
    #text(1.2em, weight: "bold")[Explotación de la información] \
    #v(0.5em)
    #text(2em, weight: "bold")[Práctica 2 -- Indexador] \
    #v(1em)
    Enrique Calatayud García \
    #v(0.1em)
    #datetime.today().display("[day] de Abril de [year]")
  ]
]
#v(1cm)

#show outline: set block(below:0.9em)
#outline()

#set heading(numbering: "1.")
#show heading: set block(below:0.8em)


= Introducción.
Se pretende desarrollar un indexador en C++ como segunda parte del buscador completo que se va a implementar en la asignatura. Se parte del tokenizador de la anterior entrega, el cual se usará para procesar los textos de entrada previos a su indexación. El indexador deberá ser óptimo tanto en rendimiento como en uso de memoria.

Como en el tokenizador, se compilará el Indexador sin optimizaciones ni librerías externas además de la STL.

== Hipótesis de partida.
Se parte de la especificación de la clase `indexador.h` proporcionada en los materiales de la asignatura. El indexador deberá leer una serie de documentos y ser capaz de guardar un índice invertido de los términos indexados. Cuando se busque un término concreto en el índice, el indexador deberá devolver su frecuencia total, en que documentos aparece, así como la frecuencia y las posiciones en las que aparece dicho término dentro de un documento dado.

Además, el indexador guardará un índice con los documentos indexados y sus metadatos. Tambien guardará estadísticas relativas a la colección de documentos (Número total de términos, número total de términos diferentes, etc.)

Por último, también deberá procesar preguntas e indexarlas de la misma forma que los documentos en una estructura a parte. El procesamiento de todos los términos en el indexador podrá pasar por un stemmer y posteriormente por un filtrado de palabras de parada.


= Implementación.
== Algoritmo.
=== Indexar.
La función principal del Indexador es `IndexadorHash::Indexar()`, el algoritmo principal, ***llama a la función Tokenizar::TokenizarListaFicheros()*** con la lista de ficheros pasada por argumentos. Después, llama a `IndexadorHash::IndexarDoc(documento)`, creada para mantener la limpieza y  organización del código.

Esta función, de forma general, sigue los siguientes pasos:

#set enum(full: true)

+ Comprueba si el documento estaba ya indexado o no:
  + En caso de estarlo, deberá comprobar si ha sido modificado o no mediante el atributo de la clase `InfDoc`. Si ha sido modificado deberá borrar las estadísticas de todos los términos que aparecen en ese documento, para después volver a leerlo. Si el documento ya está indexado y no ha sido modificado, se cierra y se continúa con el siguiente.
  + En caso de no estarlo, se le asigna una nueva id basado en el número actual de documentos indexados.
+ Abre el documento tokenizado, el cual contendrá un token por línea.
+  Para cada token, se pasa por el stemmer si el parámetro así lo indica y se compara con las palabras de parada. Además, aumenta las estadísticas del documento y del término.
+ Si el termino está indexado no cuenta como palabra diferente. Si no lo está, se añade al índice. 


=== Otras funciones.

Otra función compleja es `IndexadorHash::GuardarIndexacion()`, para la implementación de esta se ha optado por dividir el output en 4 documentos diferentes dentro del directorio. 

El primer documento `config.txt`, contendrá, en cada línea un atributo del indexador, en el siguiente orden: `ficheroStopWords`, `delimitadores`, `casosEspeciales`, `pasarAminuscSinAcentos`, `tipoStemmr`, `almacenarPosTerm`. En la última línea, contendrá todos los atributos de `informacionColeccionDocs` separados por espacios.

El fichero `documentos.txt`, contendrá en la primera línea el número total de documentos indexados y después la información relevante al cada documento en una misma línea.

En el archivo `terminos.txt`, de forma similar al de documentos, se guardará el número total de términos indexados en la primera línea y después en una misma línea separda por espacios, el nombre del término, su frecuencia global, el número total de documentos en los que aparece. Seguidamente se guardará para cada documento su id, su frecuencia en ese documento y la serie de posiciones en las que aparece.

Por último, `pregunta.txt` contendrá los términos de la pregunta con el mismo formato que `terminos.txt`.

== Estructuras de datos.
Las estructuras más importantes en un indexador son los propios índices, tanto el de término como el de documentos. En este caso se han mantenido las tablas Hash (`std::unordered_map<>`) del fichero .h original. Pese a que puedan ocupar más memoria que un vector, son mucho más rápidas en la búsqueda de términos mediante hashing. Por la naturalea del algoritmo, son mucho más comunes las búsquedas que las inserciones. 

Otra estructura muy relevante en el rendimiento del indexador es la lista de documentos de un término, en la que también se ha mantenido la tabla Hash. 

La única estructura de datos importante en la que se ha cambiado el tipo es en `l_pos` de `InfTermDoc`, en la cual se ha decidido usar un `std::vector<int>` en lugar de un `std::list<int>`. Debido a que el vector ocupa mucha menos memoria, ya que la lista doblemente enlazada guarda información para cada nodo que no es relevante en esta implementación.

= Justificación.

== Tokenizar lista de Ficheros vs Tokenizar.

En un primer lugar, tokenizar cada línea del archivo directamente puede parecer más eficiente. Sin embargo, como para la entrega anterior se optimizó únicamente la función `Tokenizador::TokenizarListaFicheros()`, ha resultado obtener un rendimiento muy superior. El único contra tiempo es que el indexador debe borrar todos los archivos .tk antes de leer los documentos.

== Guardar las stop words filtradas.

El atributo del indexador stopWords está pensado (por las pruebas unitarias proporcionadas), para almacenar las palabras de parada del archivo completas, es decir, sin pasar por el stemmer. El problema es que si se usa stemmer, se deberá pasar por las paradas de parada en cada iteración antes de comparar con el término stemmizado. Guardando un nuevo conjunto de palabras de parada (`stopWordsFiltradas`) se soluciona el problema.

== Vector vs Lista.

En c++, el objeto `std::list<>` implementa una lista doblemente enlazada, por lo que para cada nodo guarda un puntero al nodo anterior y siguiente. Sin embargo `std::vector<>` funciona de forma más similar a un array, guardando los datos en posiciones contiguas de memoria. En este caso se usa para guardar la lista de posiciones que son enteros, por lo que no se van a guardar punteros a esos datos, por lo tanto, da igual que el vector reasigne memoria y cambien las referencias.

== Uso óptimo de unordered_map.

Para minimizar el hashing, que es la parte más lenta de buscar en un map, se ha hecho uso de la función find, la cual devuelve un iterador por el que se puede acceder a la clave y el valor del nodo. Por ejemplo, cuando un término es nuevo, se busca un iterador, si el iterador es un puntero al final del map se inserta, y devuelve un iterador al nuevo nodo. Esto evita usar `std::unordered_map::operator[]` en exceso, sobretodo en el bucle principal de indexación. Cuando se accede a la información de un término o de un documento, se obtiene usando el operador & para obtener una referencia al mismo objeto, de forma que se pueda modificar el objeto sin necesidad de buscar más veces en la tabla hash.

= Mejoras realizadas.

La primera versión probada del indexador funcional tardaba ***2'19s*** en indexar loss 717 documentos y ocupaba ***112.692 KBytes*** medidos con memory.cpp. Si bien el rendimiento depende del equipo en el que se ejecute, todos los tiempos han sido medidos en las mismas condiciones para poder compararlos.

== Tokenizar lista ficheros.

La primera mejora implementada fue tokenizar la lista de ficheros entera. La justificación ya se ha comentado en el apartado anterior, este cambio supuso bajar a ***1.86s***, no supuso mejora en la memoria utilizada.

== Reducir las llamadas a operator[].
Usando perf, se observó que el ***17% del tiempo de ejecución era en operator[]***
Únicamente este cambio, explicado anteriormente, hizo que el indexador tardase ***1.38s*** en completar la indexación, tampoco bajó el uso de memoria. 

Un ejemplo de código de la primera versión, en el bucle principal de indexación:

#code()[
  ```cpp
  this->indiceDocs[doc].setTamBytes(tamBytesDoc);
  this->indiceDocs[doc].setModTime(fechaModDoc);
  ```
]

Se cambió por:
#code()[
  ```cpp
  InfDoc& docActual = this->indiceDocs[doc];
  docActual.setTamBytes(tamBytesDoc);
  docActual.setModTime(fechaModDoc);
  ```
]

Y:
#code()[
  ```cpp
  if (this->indice.count(token) == 0)
  InformacionTermino& infoTerm = this->indice[token];
  ```
]

Se cambió por:
#code()[
  ```cpp
  auto itTerm = this->indice.find(token);
  if (itTerm == this->indice.end()){
    itTerm = this->indice.insert(make_pair(token, InformacionTermino())).first;
  }
  InformacionTermino& infoTerm = itTerm->second;
  ```
]

== Sistema de caché en l_docs

Otro punto donde habían muchos accesos al operador [] era en `IndexadorInformacion::ObtenerInfTermDoc()`, que devuelve el objeto `InfTermDoc` del un documento en un término. Se implementó un sistema de caché basado en el principio de que lo más probable es que si un término aparece en un documento, la siguiente consulta vuelva a ser sobre el mismo documento, de forma que se guarda una referencia al último objeto `InfTermDoc` devuelto y a su id, comprobando la id primero en lugar de buscarla en el mapa.

== Uso de vector 

Como se ha comentado anteriormente, el uso de vector para almacenar las posiciones de cada término en un documento supuso ***una reducción de memoria de 112.000 KBytes a 108260 KBytes***.

También ***se intentó usar vector en l_docs*** de InformaciónTermino, que si bien supuso una mejora en la complejidad espacial, empeoró notablemente el rendimiento. Ya que las búsquedas son mucho más comunes que en l_pos.

== Reserve
Cuando los `std::unordered_map` se llenan, necesitan pedir más memoria para los nuevos nodos al SO. Utilizando reserven en el constructor, ***se redujo el tiempo de 1'38s a 1'21***, como un indexador normalmente se va a usar en colecciones grandes, reservar una cantidad alta en el constructor ahorra numerosas reservas nuevas.

Se experimentó con reserve también en l_docs y l_pos, sin embargo, penalizaba la complejidad espacial. Por ejemplo, se probó a reservar posiciones cuando l_docs pasaba de cierto umbral, basado en la premisa de que si un término empieza a aparecer en varios documentos, seguramente sea común y aparezca en casi todos. ***Esto último fue descartado***.

= Análisis de eficiencia computacional

Dado que en el apartado anterior ya se ha desglosado la evolución del rendimiento a lo largo del desarrollo, en esta sección se presenta el análisis de la versión final y más optimizada del indexador, respaldado por herramientas de perfilado en sistemas Linux.

Todas las pruebas finales se han ejecutado bajo las mismas condiciones de hardware y sistema operativo, procesando la colección de prueba, con el almacenamiento de posiciones activado (`almacenarPosTerm = true`) y haciendo uso del Stemmer de Porter (`tipoStemmer = 1`). 

== Análisis de Tiempo de Ejecución (Profiling)

El tiempo total de ejecución medido en la versión final ha sido de ***1.26 segundos***. 

Para analizar dónde invierte el tiempo la CPU, se ha utilizado la herramienta `perf`. Al generar el reporte de rendimiento (`perf report --stdio -g`), se han extraído las siguientes conclusiones sobre la carga computacional:

- **Procesamiento de Documentos (`IndexarDoc`):** Esta función concentra aproximadamente el **26%** del tiempo total de ejecución. Es el núcleo del algoritmo y su carga es la justificada y esperada.
- **Gestión de Tablas Hash:** Analizando en profundidad el bucle de indexación, se observa que el mayor esfuerzo del procesador recae en la resolución de colisiones, inserciones y búsquedas en los `std::unordered_map`. Las operaciones internas de los constructores de nodos y búsquedas base consumen alrededor de un **14%** del tiempo total del programa.
- **Procesamiento de Lenguaje:** El algoritmo de derivación léxica (Stemmer de Porter) representa únicamente un **2.16%** del coste total, y la tokenización previa un **7.81%**. Esto demuestra que el tratamiento de las cadenas (*strings*) está muy optimizado y el grueso computacional recae, de forma natural, en el acceso a las estructuras de datos.

== Análisis de Memoria y Complejidad Espacial

Para el análisis del uso de memoria, se ha empleado la herramienta de monitorización `memory`, la cual realiza un muestreo periódico (16 veces por segundo) del fichero `/proc/<pid>/status` del sistema operativo durante la ejecución del programa.

Según el reporte generado, el **pico máximo de memoria RAM** alcanzado durante la indexación de la colección se sitúa en ***81.696 KBytes***. El desglose de esta memoria es el siguiente:

- **Memoria de Datos (Heap): 81.560 KBytes**. Representa casi la totalidad de la memoria (99.8%). Esto es producto directo de la reserva dinámica de memoria realizada al instanciar los nuevos elementos y nodos de los `std::unordered_map` globales y locales. Gracias a la sustitución de `std::list` por `std::vector` en la clase `InfTermDoc` para almacenar las posiciones, se logró reducir notablemente este valor al evitar la sobrecarga de punteros de las listas doblemente enlazadas.
- **Memoria de Pila (Stack): 136 KBytes**. Un uso de pila mínimo y muy eficiente, demostrando que no existen recursividades profundas ni copias innecesarias de variables por valor en las llamadas a funciones, habiendo hecho un uso correcto de las referencias en C++.

== Conclusión de la optimización

#align(center)[
  #table(
    columns: (auto, auto, auto),
    inset: 10pt,
    align: horizon,
    fill: (x, y) => if y == 0 { luma(230) } else { none },
    [*Versión*], [*Tiempo de ejecución*], [*Memoria máxima (Heap)*],
    [Inicial (sin optimizar)], [2.19 s], [112.692 KB],
    [Mejora Tokenizador], [1.86 s], [112.692 KB],
    [Optimización iteradores / caché], [1.38 s], [112.692 KB],
    [Versión Final (std::vector y Reserve)], [*1.26 s*], [*81.696 KB*],
  )
]

