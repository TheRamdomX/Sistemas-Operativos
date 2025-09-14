#include <iostream>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <fcntl.h>
#include <cstring> 
#include <ctime> 

using namespace std;

#define FIFO_FILE "votos"
#define FIFO_T "Tiempo"
#define FIFO_N "N"

int main() {

    char Num_Jugadores[100];
    mkfifo(FIFO_FILE, 0666);
    mkfifo(FIFO_N, 0666);

    // Crear el proceso observador
    if (fork() == 0) {
        execlp("./observador","",NULL);
    }

    //Cin a char[]
    //cout << "Ingresa un numero: ";
    //cin.getline(Num_Jugadores, sizeof(Num_Jugadores)); 
    cout << "N° en el codigo main; ";
    Num_Jugadores[0] = '4';

    cout << "El Juego se esta armando..." << endl;

    //Notificar N a Observador
    int fd = open(FIFO_N, O_WRONLY);
    write(fd, Num_Jugadores, strlen(Num_Jugadores) + 1);  
    close(fd);

    //char[] a int
    int N = atoi(Num_Jugadores);

    // Crear los procesos jugadores
    for (int i = 0; i < N; ++i) {
        pid_t pid = fork();
        sleep(2);
        if (pid == 0) {
            
            execlp("./jugador","",NULL);
        } 
    }

    // Esperar a que terminen todos los procesos hijos
    for (int i = 0; i < N+ 1 ; i++) {
        wait(NULL);
    }

    return 0;
}


//srand(time(NULL));
//    saldo=rand()%(50000001-0);
