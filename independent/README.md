Verificación independiente de planes723

Desde la raíz del proyecto ejecutar `make alternate`. Equivale a

```sh
mkdir -p tmp
python3 independent/gen.py
clang -std=c17 -O3 -Wall independent/check.c -o tmp/check
tmp/check < tmp/d2.dat
tmp/check < tmp/d3.dat
```

gen.py calcula las etiquetas de incidencia. Genera las cuaternas de puntos cuya
unión de etiquetas cubre los seis planos y en las que cada índice que figure
en dos etiquetas figura en las cuatro. Para cada clase U repetida de m puntos
encuentra un punto x de etiqueta única tal que un v de U admite exactamente m
bloques candidatos por xv, cada uno con sus otros tres puntos de etiquetas
únicas. Estos m triples son idénticos para todos los v de U. En una solución,
los m puntos de U usan los m triples sin repetición por unicidad de pares. Se
fija una biyección arbitraria para cada clase. Las elecciones son compatibles
porque los triples sólo usan puntos cuyas etiquetas son únicas. Se eliminan
candidatos que repetirían un par de un bloque fijado.

check.c enumera por enlaces danzantes las coberturas exactas de los 780 pares,
sin más reducciones. En cada hoja toma para cada eje común a dos planos
seleccionados el mayor punto exterior a su unión y lo une a los cuatro puntos
del eje. Comprueba de forma directa si los 78 pares del conjunto resultante
de 13 puntos están cerrados, caso en que hay un tercer plano. Si la prueba
no detecta un tercer plano, busca una pareja de bloques disjuntos sin
extensión a una partición. Selecciona siempre el primer punto libre y prueba
todos sus bloques disjuntos de los ya elegidos.

Salida
d=2  canonical 404224 closed 159958 fail 244266 trials 722726 nodes 4241911
d=3  canonical 508928 closed 193084 fail 315844 trials 885091 nodes 5093639

Los recuentos se refieren a los planos seleccionados en el orden fijo. Se
han identificado las permutaciones de puntos con etiquetas iguales. Puede
haber isomorfismos adicionales.

## Second report

Run `make audit-followup` at the repository root. [The alternative parity check](odd.cpp) uses reversed normalization, bitsets and an iterative choice of the remaining forms. [The second partition check](resolutions.cpp) receives the same block systems via [the exporter](export_designs.py). It branches on the last free point and uses a separate exact-cover routine. It generates subplanes by closing triples of points under joins. It is slower than the primary check. This audit independently verifies the extension test and parity enumeration. It shares the generation of the 158 input designs.

The separate [graph enumeration](links.cpp) constructs the 1,044 unlabeled graphs on seven vertices and extends each by one vertex. It uses a depth-first path test, Havel–Hakimi degree checks and a separate interval computation. Its counts and minima must match [the recorded output](links.txt).
