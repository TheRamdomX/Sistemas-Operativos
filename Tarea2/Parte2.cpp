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

        DasneyMutex.lock();
        if (DasneySeries > 0) {
            DasneySeries -= (0.5 * (rand() % 4)); 
            cout << "Profesor " << id << " en Disney ve series. Series restantes: " << DasneySeries << endl;
        }
        DasneyMutex.unlock();
    }
}

void profesorBetflix(int id) {
    for (int i = 0; i < 10; i++) { 
        this_thread::sleep_for(chrono::milliseconds(100));

        BetflixMutex.lock();
        if (BetflixSeries > 0) {
            BetflixSeries -= (0.5 * (rand() % 4)); 
            cout << "Profesor " << id << " en Netflix ve series. Series restantes: " << BetflixSeries << endl;
        }
        BetflixMutex.unlock();
    }
}

// Deadlock
void deadlockExample() {
    lock_guard<mutex> lock1(DasneyMutex);
    this_thread::sleep_for(chrono::milliseconds(100));
    lock_guard<mutex> lock2(BetflixMutex);
    cout << "Deadlock ocurrido entre Disney y Netflix." << endl;
}

// Livelock
void livelockExample() {
    while (true) {
        if (DasneyMutex.try_lock()) {
            if (BetflixMutex.try_lock()) {
                cout << "Livelock evitado temporalmente entre Disney y Netflix." << endl;
                BetflixMutex.unlock();
                DasneyMutex.unlock();
                break;
            } else {
                DasneyMutex.unlock();
                this_thread::sleep_for(chrono::milliseconds(50)); 
            }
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

    thread deadlockThread(deadlockExample);
    thread livelockThread(livelockExample);

    for (auto &prof : profesores) {
        prof.join();
    }

    deadlockThread.join();
    livelockThread.join();

    return 0;
}