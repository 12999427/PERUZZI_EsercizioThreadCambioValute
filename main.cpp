#include <iostream>
#include <fstream>
#include <thread>
#include <atomic> //se volglio, come alternativa ai lock
#include <mutex>

//RICONTROLO SIA SE E' TUTTO GIUSTO, SIA SE E' GIUSTO COFRONTNANDO COI 2 ES PRECEDENTI

//https://www.w3schools.com/cpp/cpp_files.asp

float EuroSterlina(void) {
    return((rand()%32)+90)/100.0;
}

float SterlinaDollaro(void) {
    return((rand()%26)+90)/100.0;
}

float EuroDollaro(void) {
    return((rand()%31)+85)/100.0;
}

struct ElencoTassiConversione
{
    long timestamp;
    float EuroSterlina;
    float SterlinaDollaro;
    float EuroDollaro;
};

long GetTimestamp()
{
    time_t timestamp;
    time(&timestamp);
    return timestamp;
}

ElencoTassiConversione elencoTassi;
std::mutex SharedDataLock;
bool programma_esecuzione = true;

void ThreadEuroSterline() {
    while (programma_esecuzione) {
        SharedDataLock.lock();
        elencoTassi.EuroSterlina = EuroSterlina();
        elencoTassi.timestamp = GetTimestamp();
        SharedDataLock.unlock();
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
}

void ThreadSterlinaDollaro() {
    while (programma_esecuzione) {
        SharedDataLock.lock();
        elencoTassi.SterlinaDollaro = SterlinaDollaro();
        elencoTassi.timestamp = GetTimestamp();
        SharedDataLock.unlock();
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
}

void ThreadEuroDollaro() {
    while (programma_esecuzione) {
        SharedDataLock.lock();
        elencoTassi.EuroDollaro = EuroDollaro();
        elencoTassi.timestamp = GetTimestamp();
        SharedDataLock.unlock();
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
}

void ThreadConsumatore(std::ofstream * file) {
    while (programma_esecuzione) {
        SharedDataLock.lock();
        std::cout << elencoTassi.timestamp  << "\t" <<  elencoTassi.EuroDollaro  << "\t" <<  elencoTassi.EuroSterlina  << "\t" <<  elencoTassi.SterlinaDollaro << std::endl;
        *file << elencoTassi.timestamp << "\t" << elencoTassi.EuroDollaro  << "\t" <<  elencoTassi.EuroSterlina  << "\t" <<  elencoTassi.SterlinaDollaro << std::endl;
        SharedDataLock.unlock();
        std::this_thread::sleep_for(std::chrono::milliseconds(1000));
    }
}


int main() {
    srand(time(NULL));
    std::ofstream FileOutput("fileOut.csv");

    std::thread t1(ThreadEuroSterline);
    std::thread t2(ThreadEuroDollaro);
    std::thread t3(ThreadSterlinaDollaro);

    std::thread tc(ThreadConsumatore, &FileOutput);


    std::this_thread::sleep_for(std::chrono::milliseconds(5000));

    programma_esecuzione = false;

    t1.join();
    t2.join();
    t3.join();
    tc.join();

    std::cout << "Terminato";

    return 0;
}
