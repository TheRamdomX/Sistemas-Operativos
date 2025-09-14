#include <iostream>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <fcntl.h>
#include <cstring> 
#include <vector>
#include <ctime> 

using namespace std;

#define FIFO_FILE "votos"
#define FIFO_T "Tiempo"
#define FIFO_N "N"

int main(){

    sleep(3);

    int fd;
    char voto[100];
    char N[100];
    ssize_t bytes_read;

    //Recivir N de Main
    fd = open(FIFO_N, O_RDONLY);
    bytes_read = read(fd, N, sizeof(N) - 1);
    N[bytes_read] = '\0';

    //Char[] a int
    int Num_Jugadores = atoi(N);
    close(fd);


    sleep(4);


    int PIDs[Num_Jugadores];

    for (int i = 0; i < Num_Jugadores; i++){
        //Recivir PID de jugadores
        fd = open(FIFO_FILE, O_RDONLY);
        bytes_read = read(fd, voto, sizeof(voto) - 1);
        voto[bytes_read] = '\0';

        //Guardar PIDs
        PIDs[i] = atoi(voto);

        cout << "Observador: Jugador N°"<< i <<" #"<< voto << " se ha unido al juego " << endl;
        close(fd);

        sleep(0.5);

        //Enviar N a Jugadores
        fd = open(FIFO_N, O_WRONLY);
        write(fd, N, strlen(N) + 1);  
        close(fd);

        sleep(2);
    }

    int cancion;
    char tiempo[10];
    srand(time(0));

    int Eliminado[Num_Jugadores];
    int votos[Num_Jugadores];


    vector<int> Disponible;
    for (int i = 0; i < Num_Jugadores; ++i) {
        Disponible.push_back(i);
    }

    for (int i = 0; i < Num_Jugadores -1 ; i++){

        //Generar tiempo de cancion
        srand(time(NULL));
        cancion = ((rand()% 5) + 1);

        cout << "La cancion durara " << cancion  + 1 << " Segundos aproximadamente" << endl;

        for (int j = 0; j < i; j++){
        
            //Int a char[]
            snprintf(tiempo, sizeof(tiempo), "%d", cancion);

            //Enviar Cancion a Jugadores
            fd = open(FIFO_T, O_WRONLY);
            write(fd, tiempo, strlen(tiempo) + 1);  
            close(fd);

            sleep(0.5);

            //Recivir voto de jugadores
            fd = open(FIFO_FILE, O_RDONLY);
            bytes_read = read(fd, voto, sizeof(voto) - 1);
            voto[bytes_read] = '\0';

            //Char[] a int
            Eliminado[j] = atoi(voto);
            close(fd);

            votos[j]=0;

            sleep(2);
        }


        for (int k = 0; k < i; k++){
            votos[Eliminado[k]]++;
            //cout << "Jugador #" << PIDs[k] << " voto por: N°" << Eliminado[k]  << endl;
        }

        int max = -10;
        for (int l = 0; l < i; l++){         
            //cout << " votos por: N°" << votos[l]  << endl;
            if (max > votos[l]){
                max = l;
            }else if (max = votos[l]){
                int random_choice = rand() % 2;
                max = (random_choice == 0) ? votos[l] : max;
            }
        }
        
        if (max == -10) max = 0;
        for (int m = 0; m < Disponible.size(); m++){
            if(max == Disponible[m]){
                Disponible.erase(Disponible.begin() + m);
            }else if (m == Disponible.size() - 1){
                int aux = (rand()% Disponible.size());
                max = Disponible[aux];
                Disponible.erase(Disponible.begin() + aux );
            }       
        }
        
        
            

        kill(PIDs[max], SIGUSR1 );

        sleep(cancion);
        
        
    }
    
    cout << "el Jugador #" << Disponible[0] << " Ha ganado" << endl;
    exit(0);
return 0;

}

