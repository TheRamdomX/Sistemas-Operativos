#include <iostream>
#include <thread>
#include <mutex>
#include <vector>
#include <cstdlib>
#include <chrono>

using namespace std;

mutex DasneyMutex;
mutex BetflixMutex;
int DasneySeries = 10 + rand() % 6;
int BetflixSeries = 10 + rand() % 6;

void profesorDasney(int id) {
    for (int i = 0; i < 10; i++) { 
        this_thread::sleep_for(chrono::milliseconds(100));

        lock_guard<mutex> lock(DasneyMutex);
        if (DasneySeries > 0) {
            DasneySeries -= (0.5 * (rand() % 4));
            cout << "Profesor " << id << " en Disney. Series restantes: " << DasneySeries << endl;
        }
    }
}
void profesorBetflix(int id) {
    for (int i = 0; i < 10; i++) { 
        this_thread::sleep_for(chrono::milliseconds(100));

        lock_guard<mutex> lock(BetflixMutex);
        if (BetflixSeries > 0) {
            BetflixSeries -= (0.5 * (rand() % 4)); 
            cout << "Profesor " << id << " en Netflix. Series restantes: " << BetflixSeries << endl;
        }
    }
}
int main() {
    srand(time(0));
    vector<thread> profesores;
    for (int i = 0; i < 6; i++) { 
        profesores.emplace_back(profesorDasney, i + 1);
    }
    for (int i = 0; i < 6; i++) { 
        profesores.emplace_back(profesorBetflix, i + 7);
    }
    for (auto &prof : profesores) {
        prof.join();
    }
    return 0;
}