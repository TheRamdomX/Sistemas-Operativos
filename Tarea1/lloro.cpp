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

int main(){
    int PID = getpid();
    cout << "Jugador #"<< PID <<  ": lloro, me amurro y me voy" << endl;
    exit(0);

 return 0;
}