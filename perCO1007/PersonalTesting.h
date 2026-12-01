#ifndef GENE_H
#define GENE_H

// #pragma once

// #include "main.h"
#include <iomanip>
#include <random>
// bool foo_algo();


template <typename T>
void Task5(
    int CurrentIdx,
    int FromIdx = -1,
    int MaxIdx = -1,
    T* AdjMatrix = nullptr,
    int* coords = nullptr,
    double* riskMatrix_t3 = nullptr
);


template <typename T>
void Task1 (int CurrentIdx, 
    int FromIdx = -1, 
    int MaxIdx=-1, T*AdjMatrix = nullptr, int* coords = nullptr
     , double* riskMatrix_t3 = nullptr );



template <typename T>
void Task2 (int CurrentIdx, 
    int FromIdx = -1, 
    int MaxIdx=-1, 
    T*AdjMatrix = nullptr, int* coords = nullptr , double* riskMatrix_t3 = nullptr );


template <typename T>
void Task3 (int CurrentIdx, 
    int FromIdx = -1, 
    int MaxIdx=-1, 
    T*AdjMatrix = nullptr, int* coords = nullptr , double* riskMatrix_t3 = nullptr );


template <typename T>
void Task4 (int CurrentIdx, 
    int FromIdx = -1, 
    int MaxIdx=-1, 
    T*AdjMatrix = nullptr, int* coords = nullptr , double* riskMatrix_t3 = nullptr );
// extern std::mt19937 gen(std::random_device{}());
extern std::mt19937 gen;



template <typename T>
void DFSMazeLoop(
    int loopnum,
    int CurrentIdx,
    int FromIdx = -1,
    bool* HasVisited = nullptr,
    int MinIdx = 0,
    int MaxIdx = -1,
    T* AdjMatrix = nullptr,
    void (*func)(int, int, int, T*, int*, double*) = nullptr,
    int* coords = nullptr,
    double* riskMatrix_t3 = nullptr
);
#endif