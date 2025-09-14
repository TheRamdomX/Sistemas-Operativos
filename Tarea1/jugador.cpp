#include <iostream>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <fcntl.h>
#include <algorithm> 
#include <cstring> 

using namespace std;

#define FIFO_FILE "votos"
#define FIFO_T "Tiempo"
#define FIFO_N "N"

void handle_signal(int signal) {
    execlp("./lloro","",NULL);
}

int main() {
    
    struct sigaction sa;
    sa.sa_handler = handle_signal;
    sigemptyset(&sa.sa_mask); // Limpiar la máscara de señales
    sa.sa_flags = 0;
    sigaction(SIGUSR1, &sa, NULL);

    int fd;
    char buffer[100]; 
    pid_t PID = getpid();
    ssize_t bytes_read;

    //pid_t a char[]
    snprintf(buffer, sizeof(buffer), "%d", PID);

    //enviar PID a Observador
    fd = open(FIFO_FILE, O_WRONLY);
    write(fd, buffer, strlen(buffer) + 1);  // +1 por caracter nulo
    close(fd);

    sleep(0.5);

    //Recivir N de Observador
    fd = open(FIFO_N, O_RDONLY);
    bytes_read = read(fd, buffer, sizeof(buffer) - 1);
    buffer[bytes_read] = '\0';
    close(fd);

    //char[] a int
    int Num_Jugadores = atoi(buffer);

    //esperar a los demas jugadores
    for (int i = 0; i < Num_Jugadores ; i++){
        sleep(2);
    }
    
    //printf( "Jugador #%d se ha Desconectado \n", PID);

    int cancion;
    srand(time(0));
    int voto;



    for (int i = 0; i < (Num_Jugadores - 1) ; i++){

        //Recivir tiempo de Cancion
        fd = open(FIFO_T, O_RDONLY);
        bytes_read = read(fd, buffer, sizeof(buffer) - 1);
        buffer[bytes_read] = '\0';
        close(fd);

        //char[] a int
        cancion = atoi(buffer);
        
        sleep(0.5);
   
        //Emitir voto
        srand(time(NULL));
        voto = ((rand()% Num_Jugadores) + 1);

        //Int a char[]
        snprintf(buffer, sizeof(buffer), "%d", voto);

        //Mandar voto a Observador
        fd = open(FIFO_FILE, O_WRONLY);
        write(fd, buffer, strlen(buffer) + 1);  // +1 por caracter nulo
        close(fd);

        //Esperar a los demas jugadores
        for (int j = 0; j < (Num_Jugadores - i) ; j++){
            sleep(2);
        }
        
        sleep(cancion + (0.1 * Num_Jugadores));
        
    }
    
    exit(0);
    return 0;
}