Tarea Numero 3 SOoo

En la carpeta viene la configuracion usada en Visual Studio Code (renombrar carpeta como ".vscode"),
por lo que deberia funcionar con solo darle "play"

aun asi el compilador usado fue el g++13. Dejo los comandos para ejecutar el codigo por consola (Ububtu)

sudo apt install g++-13
cd /RUTA
g++-13 -std=c++20 T3.cpp -o T3      
./T3

En las pruebas que le he hecho, realiza todos los procedimientos con 2MB de memoria Y 5KB de tamaño de paguina
(Funciona para cualquer caso pero es el que toma menos tiempo y alcanza a durar para hacer todo jsjsjs)



Explicare a grandes rasgos como funciona el codigo:

Para simplicidad en el main se implementa un objeto, dentro de la clase se usan estructuras como vectores (RAM y Swap) para almacenar 
las páginas de memoria. Estas estructuras permiten saber qué procesos ocupan cada página y si hay espacio libre (representado por -1). 
Tambien se utiliza un mapa (unordered_map) para guardar los procesos. Esto para localizar rápidamente cualquier proceso cuando se 
necesite eliminarlo o acceder a una de sus páginas. Se utiliza FIFO (cola) para decidir que paguima reemplazar cuando la RAM está llena. 

Las Funciones implementadas son:

main
El bucle principal ejecuta la simulación. Cada 2 segundos agrega un nuevo proceso con un tamaño aleatorio. Después de 30 segundos,
cada 5 segundos elimina un proceso aleatorio y accede a una pagina de otro proceso

Funcion Add
Esta función agrega un nuevo proceso al sistema. Calcula el numero de paginas que el proceso necesita en funcion de su tamaño 
y verifica si hay suficiente espacio disponible (en RAM o swap). Las paginas se asignan primero a la RAM si hay espacio, y si no, 
a la memoria swap. Las paginas asignadas se registran en la estructura del proceso, y el proceso se almacena en el mapa Procesos. 
También actualizan los datos de uso de RAM y swap y llama a Print para mostrar el estado de la memoria

Funcion Delete
Elimina un proceso por su ID. La función busca el proceso en el mapa Procesos y, si existe libera todas las paginas asignadas 
al proceso, tanto de la RAM como del swap. Las paginas liberadas se marcan como disponibles (-1), y las metrixcas de uso de memoria se 
actualizan. También proceso se elimina del mapa y se muestra el nuevo estado de la memoria con Print

Funcion Count
Devuelve el número total de procesos actualmente almacenados en el mapa Procesos. Realmente se usa para generar un numero aleatoriocoherente 
en la selección de un proceso para eliminar o acceder

Funcion Print
Muestra el estado actual de la memoria. Imprime el contenido de la RAM y swap mostrando el numero del proceso que lo ocupa, las páginas libres se 
representan con un gion (-) 