# 🧵 Micro‑RTOS – Mini Real-Time Operating System in C++20

A complete micro-RTOS written in C++20, designed to explore and understand the fundamental concepts of embedded systems: tasks, scheduling, synchronization, inter-task communication, and IoT sensor simulation.

This project implements a minimalist yet realistic RTOS kernel capable of executing multiple concurrent tasks (simple or periodic), with support for priorities, timeouts, semaphores, mutexes, and message queues.
It also includes a sensor simulator (temperature, humidity, light, motion) that allows for testing a complete IoT pipeline without hardware.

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
