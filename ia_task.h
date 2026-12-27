#pragma once
#include <mlpack.hpp>
#include <cstring>
#include <iostream>
#include "kernel/message_queue.h"
#include "kernel/sensor_simulator.h"

inline MessageQueue fileIA;            // file réservée à l'IA
inline mlpack::DecisionTree<> arbre;   // le modèle

inline void ia_task()
{
    Message msg;
    if (!fileIA.tryReceive(msg))
        return;

    SensorData data;
    std::memcpy(&data, msg.data, sizeof(SensorData));

    arma::mat mesure(1, 1);
    mesure(0, 0) = data.value;

    arma::Row<size_t> resultat;
    arbre.Classify(mesure, resultat);

    std::cout << "    [IA] " << data.value << " C : "
              << (resultat(0) == 1 ? "ANOMALIE" : "normal") << std::endl;
}
