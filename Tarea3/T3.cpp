#include <iostream>
#include <vector>
#include <unordered_map>
#include <queue>
#include <cstdlib>
#include <ctime>
#include <thread>

using namespace std;

struct Process {
    int ID; //numero de proceso
    int Size; // Tamaño del proceso (KB)
    int NumPages; // Numero de paguinas
    vector<int> Pages; // Páginas asignadas
};

class Simulation {
private:
    int PhysicalMemory; // KB
    int VirtualMemory;  // KB
    int PageSize;       // KB
    int Used_PhysicalPages; 
    int Used_SwapPages;
    int Max_PhysicalPages;
    int Max_VirtualPages;
    
    unordered_map<int, Process> Procesos; // Procesos activos
    queue<int> FIFO; //Paguina a reemplazar 

    vector<int> RAM;  // Páginas en RAM
    vector<int> Swap; // Páginas en Swap



public:
    Simulation(int PhysicalMemory_MB, int PageSize_KB) {
        PhysicalMemory = PhysicalMemory_MB * 1024; // MB a KB
        PageSize = PageSize_KB;

        VirtualMemory = (rand() % 30 + 15) / 10.0 * PhysicalMemory; // 1.5 - 4.5

        Max_PhysicalPages = PhysicalMemory / PageSize;  // calcular espacio libre
        Max_VirtualPages = VirtualMemory / PageSize;

        RAM.resize(Max_PhysicalPages, -1);
        Swap.resize(Max_VirtualPages, -1);  // marcar como libre

        cout << "Memoria física: " << PhysicalMemory << " KB (" << Max_PhysicalPages << " páginas)" << endl;
        cout << "Memoria virtual: " << VirtualMemory << " KB (" << Max_VirtualPages << " páginas)" << endl;

        Used_PhysicalPages = 0;
        Used_SwapPages = 0;
    }

    void Add(int id, int size) {
        int NumPages = (size + PageSize - 1) / PageSize; // Redondeo
        cout << "Agregando proceso " << id << " de tamaño " << size << "KB (" << NumPages << " paginas)" << endl;

        if (NumPages > (Max_VirtualPages + Max_PhysicalPages) - (Used_PhysicalPages + Used_SwapPages)) { // Comprobar espacio
            cout << "No hay suficiente memoria " << endl;
            cout << "Simulacion terminada" << endl;
            exit(0);
        }

        Process Process; // Crear proceso
        Process.ID = id;
        Process.Size = size;
        Process.NumPages = NumPages;

        for (int i = 0; i < NumPages; ++i) {
            if (Used_PhysicalPages < Max_PhysicalPages) { // Si cabe en RAM
                for (int j = 0; j < Max_PhysicalPages; ++j) {
                    if (RAM[j] == -1) {
                        RAM[j] = id;
                        Process.Pages.push_back(j);
                        FIFO.push(j);
                        Used_PhysicalPages++;
                        break;
                    }
                }
            } else { // Si no cabe en RAM, SWAP
                for (int j = 0; j < Max_VirtualPages; ++j) {
                    if (Swap[j] == -1) {
                        Swap[j] = id;
                        Process.Pages.push_back(j + Max_PhysicalPages);
                        Used_SwapPages++;
                        break;
                    }
                }
            } 
        }

        Procesos[id] = Process;
        Print();
    }

    void Print() { //Imprimir TODA la memoria
        cout << "\nEstado de la memoria:" << endl;
        cout << "RAM: ";
        for (int page : RAM) {
            if (page == -1) {
                cout << "- ";
            } else {
                cout << page << " ";
            }
        }
        cout << endl << "\nSwap: ";
        for (int page : Swap) {
            if (page == -1) {
                cout << "- ";
            } else {
                cout << page << " ";
            }
        }
        cout << "\n" << endl;
    }

    int Count(){
        return Procesos.size();
    }

    void Remove(int id) {
        cout << "Eliminando proceso " << id << endl;

        if (Procesos.find(id) == Procesos.end()) { //si ya se elimino
            cout << "El proceso " << id << " ya no existe" << endl;
            return;
        }

        Process process = Procesos[id];
        for (int Page : process.Pages) {
            if (Page < Max_PhysicalPages) {//Ram
                RAM[Page] = -1;
                Used_PhysicalPages--;
            } else {
                Swap[Page - Max_PhysicalPages] = -1;//Swap
                Used_SwapPages--;
            }
        }

        Procesos.erase(id);
        Print();
    }

    void Access(int id) {
        if (Procesos.find(id) == Procesos.end()) { // Si ya se elimino
            cout << "El proceso " << id << " no existe" << endl;
            return;
        }

        Process process = Procesos[id];
        int Page = rand() % process.NumPages;// seleccionar paguina del proceso
        int PageIndex = process.Pages[Page];

        cout << "Accediendo a la página " << PageIndex << " del proceso " << id << endl;

        if (PageIndex < Max_PhysicalPages) {
            cout << "La pagina ya esta en RAM" << endl;
        } else {
            cout << "Moviendo la pagina de Swap a RAM" << endl;
            if (Used_PhysicalPages < Max_PhysicalPages) {
                for (int i = 0; i < Max_PhysicalPages; ++i) { // si hay espacio en RAM
                    if (RAM[i] == -1) {
                        RAM[i] = id;
                        FIFO.push(i);
                        Used_PhysicalPages++;
                        Swap[PageIndex - Max_PhysicalPages] = -1;
                        Used_SwapPages--;
                        break;
                    }
                }
            } else {  //si no hay espacio en RAM
                int replacedPage = FIFO.front();
                FIFO.pop();
                cout << "Reemplazando pagina " << replacedPage << " en RAM" << endl;
                RAM[replacedPage] = id;
                Swap[PageIndex - Max_PhysicalPages] = -1;
                Used_SwapPages--;
                FIFO.push(replacedPage);
            }
        }

        Print();
    }
};

int main() {
    srand(time(0));

    int Physical_Memory, Page_Size;
    cout << "Tamaño de la memoria en MB: ";
    cin >> Physical_Memory;
    cout << "Tamaño de cada pagina en KB: ";
    cin >> Page_Size;

    Simulation Simulator(Physical_Memory, Page_Size); 

    int ProcessID = 1;
    time_t Start = time(nullptr);

    while (true) {
        time_t Time = time(nullptr);
        int time = difftime(Time, Start);

        if (time % 2 == 0) {//cada 2 seg
            Simulator.Add(ProcessID, (rand() % 100 + 1) * Page_Size);
            ProcessID++;
        }

        if (time >= 30 && time % 5 == 0) {// cada 5 seg desde el seg 30
            int Random_Process = rand() % Simulator.Count();
            Simulator.Remove(Random_Process);
            int Random_Process2 = rand() % Simulator.Count();
            Simulator.Access(Random_Process2);
        }

        this_thread::sleep_for(chrono::seconds(1));//para que se ejecute cada 1 Seg
    }

    return 0;
}