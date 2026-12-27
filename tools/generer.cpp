#include "kernel/sensor_simulator.h"
#include <cstdlib>
#include <fstream>

int main() {
    TemperatureSensor capteur(22.0f, 1.5f);
    std::ofstream fichier("temperatures.csv");

    for (int i = 0; i < 1000; i++) {
        float valeur = capteur.read(i).value;
        int anormal = 0;

        if (std::rand() % 10 == 0) {   // environ 1 fois sur 10
            valeur += (std::rand() % 2 == 0) ? 15.0f : -15.0f;
            anormal = 1;
        }

        fichier << valeur << "," << anormal << "\n";
    }
}
