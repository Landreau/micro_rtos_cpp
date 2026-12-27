# 🧵 Micro‑RTOS – Mini Real-Time Operating System in C++20

A complete micro-RTOS written in C++17, designed to explore and understand the fundamental concepts of embedded systems: tasks, scheduling, synchronization, inter-task communication, and IoT sensor simulation.

This project implements a minimalist yet realistic RTOS kernel capable of executing multiple concurrent tasks (simple or periodic), with support for priorities, timeouts, semaphores, mutexes, and message queues.
It also includes a sensor simulator (temperature, humidity, light, motion) that allows for testing a complete IoT pipeline without hardware.

## Fonctionnement

- **Ordonnanceur coopératif** : chaque tâche s'exécute entièrement avant
  qu'une autre puisse commencer. Une tâche longue retarde toutes les autres,
  même les plus prioritaires.
- **Délai** : `delay` ne suspend pas le contexte. Il marque la tâche `DELAYED`,
  et la fonction doit ensuite retourner d'elle-même. Après le délai, elle est
  rappelée depuis le début et doit mémoriser son étape.
- **Messages** : lire un message le retire de la file. Chaque consommateur a
  donc sa propre file, et le producteur envoie une copie dans chacune.

## Détection d'anomalies (mlpack)

Prérequis : `libmlpack-dev` (pour les dépendances) et les sources de mlpack
clonées à côté de ce dépôt (`git clone https://github.com/mlpack/mlpack.git`).

```bash
cmake -S . -B build
cmake --build build
cd build
./generer      # crée temperatures.csv
./entrainer    # crée arbre.bin
./sensor_demo
```

Les données sont simulées et les anomalies volontairement très visibles.
