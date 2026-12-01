#include <iostream>
#include <fstream>
#include <random>
#include <vector>
#include <stack>
#include <algorithm>
// #include <random>

#include <utility>
// #include <iomanip>//for setw
// #include <cmath>

#define Debug_bool false

#include "PersonalTesting.h"

// std::mt19937 gen(std::random_device{}());
std::mt19937 gen(std::random_device{}());

// std::mt19937 gen(0);

std::stack<int> PubVecNext;

std::vector<std::pair<int, int>> ConnectionStack;

template <typename T>
void ExampleMove (int CurrentIdx, int FromIdx = -1, int Dim=-1, T*AdjMatrix = nullptr, int* coords = nullptr , double* riskMatrix_t3 = nullptr  ){
    Dim = std::sqrt(Dim);


    std::vector<int> v = {Dim, -Dim};
    int per = CurrentIdx%Dim;
    if (per==0) v.push_back(1);
    else if (per==(Dim-1)) v.push_back(-1);
    else  {v.push_back(1);v.push_back(-1);};



    // std::mt19937 gen(std::random_device{}());
    shuffle(v.begin(), v.end(), gen);

    int perper = v.back();v.pop_back();

    for (int x : v) {
        ConnectionStack.push_back({CurrentIdx, CurrentIdx+x});

    }
    shuffle(ConnectionStack.begin(), ConnectionStack.end(), gen);

    ConnectionStack.push_back({CurrentIdx, CurrentIdx+perper});
    return;
}

template <typename T>
void ExampleMove2 (int CurrentIdx, int FromIdx = -1, int Dim=-1, T*AdjMatrix = nullptr, int* coords = nullptr , double* riskMatrix_t3 = nullptr  ){
    if (FromIdx!=-1){
        AdjMatrix[CurrentIdx*(Dim)+FromIdx]++;
    }
    for (int i=0;i<Dim;i++){
        if (i==CurrentIdx) continue;
        ConnectionStack.push_back({CurrentIdx, i});
    }
    shuffle(ConnectionStack.begin(), ConnectionStack.end(), gen);
    return;
}

template <typename T>
void ExampleMove3 (int CurrentIdx, int FromIdx = -1, int MaxIdx=-1, T*AdjMatrix = nullptr, int* coords = nullptr , double* riskMatrix_t3 = nullptr  ){
    int Dim = std::sqrt(MaxIdx);


    std::vector<int> v = {Dim, -Dim};
    int per = CurrentIdx%Dim;
    if (per==0) {v.push_back(1);v.push_back(Dim+1);v.push_back(-Dim+1);}
    else if (per==(Dim-1)) {v.push_back(-1);v.push_back(Dim-1);v.push_back(-Dim-1);}
    else  {v.push_back(1);v.push_back(-1);
            v.push_back(Dim+1);v.push_back(Dim-1);v.push_back(-Dim+1);v.push_back(-Dim-1);};




    shuffle(v.begin(), v.end(), gen);

    int perper = v.back();v.pop_back();

    for (int x : v) {
        ConnectionStack.push_back({CurrentIdx, CurrentIdx+x});


    }
    shuffle(ConnectionStack.begin(), ConnectionStack.end(), gen);

    ConnectionStack.push_back({CurrentIdx, CurrentIdx+perper});
    return;
}

template <typename T>
void ExampleMove4 (int CurrentIdx, int FromIdx = -1, int MaxIdx=-1, T*AdjMatrix = nullptr, int* coords = nullptr , double* riskMatrix_t3 = nullptr  ){

    int Dim = std::sqrt(MaxIdx);


    std::vector<int> v = {Dim, -Dim};
    int per = CurrentIdx%Dim;
    if (per==0) {v.push_back(1);v.push_back(Dim+1);v.push_back(-Dim+1);}
    else if (per==(Dim-1)) {v.push_back(-1);
        v.push_back(Dim-1);
        v.push_back(-Dim-1);}
    else  {v.push_back(1);v.push_back(-1);
            v.push_back(Dim+1);v.push_back(Dim-1);v.push_back(-Dim+1);v.push_back(-Dim-1);};



    // std::mt19937 gen(std::random_device{}());
    shuffle(v.begin(), v.end(), gen);

    // int perper = v.back();v.pop_back();//////////////
    int perper = -1;
    for (int x : v) {
        if (x==Dim+1){
            if (Debug_bool) std::cout<<"ENTER"<<std::endl;
            if  (!(CurrentIdx+Dim<MaxIdx && AdjMatrix[CurrentIdx+1]!=1&&AdjMatrix[CurrentIdx+Dim]!=1)) {if (Debug_bool) std::cout<<CurrentIdx<<" "<<CurrentIdx+x<<std::endl;
                continue;}
        }
        else if (x==-Dim+1){
            if (Debug_bool) std::cout<<"ENTER"<<std::endl;
            if(!(CurrentIdx-Dim>=0 && CurrentIdx+1<MaxIdx && AdjMatrix[CurrentIdx+1]!=1&&AdjMatrix[CurrentIdx-Dim]!=1)) {if (Debug_bool) std::cout<<CurrentIdx<<" "<<CurrentIdx+x<<std::endl;
                continue;}
        }
        else if (x==Dim-1){
            if (Debug_bool) std::cout<<"ENTER"<<std::endl;
            if  (!(CurrentIdx+Dim<MaxIdx && CurrentIdx-1>=0 && AdjMatrix[CurrentIdx-1]!=1&&AdjMatrix[CurrentIdx+Dim]!=1)) {if (Debug_bool) std::cout<<CurrentIdx<<" "<<CurrentIdx+x<<std::endl;
                continue;}
        }
        else if (x==-Dim-1){
            if (Debug_bool) std::cout<<"ENTER"<<std::endl;
            if  (!(CurrentIdx-Dim<MaxIdx && AdjMatrix[CurrentIdx-1]!=1&&AdjMatrix[CurrentIdx-Dim]!=1)) {if (Debug_bool) std::cout<<CurrentIdx<<" "<<CurrentIdx+x<<std::endl;
                continue;}
        }
        if (perper==-1) perper=x;
        
        else ConnectionStack.push_back({CurrentIdx, CurrentIdx+x});

    }
    shuffle(ConnectionStack.begin(), ConnectionStack.end(), gen);

    ConnectionStack.push_back({CurrentIdx, CurrentIdx+perper});
    return;
}




template <typename T>
void DFSMaze (int CurrentIdx, int FromIdx = -1, bool* HasVisited=nullptr, int MinIdx=0, int MaxIdx=-1, T*AdjMatrix = nullptr, void (*func)(int, int, int, T*, int*, double*) = nullptr, int* coords = nullptr , double* riskMatrix_t3 = nullptr){
    // std::cout<<"Enter DFSMaze"<<std::endl;
    if (AdjMatrix==nullptr) return;
    if (HasVisited==nullptr || MaxIdx ==-1) return;
    // int MaxIdx = Dim*Dim;
    // int MaxIdx = Dim;
    if (CurrentIdx>=MinIdx &&  CurrentIdx < MaxIdx && HasVisited[CurrentIdx]==false ){
        HasVisited[CurrentIdx] = true;
        if (Debug_bool){
        std::cout<<"From: "<<FromIdx;
        std::cout << "To: "<<CurrentIdx << std::endl;
        }
        func(CurrentIdx, FromIdx,MaxIdx,AdjMatrix,coords,riskMatrix_t3);
        // std::cout<<"Return from func in DFSMaze"<<std::endl;
    }
    // std::cout<<"DFSMaze code 1"<<std::endl;

}

// template <typename T>
// void DFSMazeLoop (int loopnum, int CurrentIdx, int FromIdx = -1, bool* HasVisited=nullptr, int MinIdx=0, int MaxIdx=-1, T*AdjMatrix = nullptr, void (*func)(int, int, int, T*, int*, double*) = nullptr, int* coords = nullptr , double* riskMatrix_t3 = nullptr){
template <typename T>
void DFSMazeLoop (int loopnum, int CurrentIdx, int FromIdx, bool* HasVisited, int MinIdx, int MaxIdx, T*AdjMatrix, void (*func)(int, int, int, T*, int*, double*) , int* coords  , double* riskMatrix_t3){
    if (MaxIdx==-1) return;
    for (int i=0;i<loopnum;i++){
        DFSMaze<T> (0,-1,HasVisited,0,MaxIdx,AdjMatrix,func,coords, riskMatrix_t3);

        // std::cout<<"DFSMaze code 1"<<std::endl;
        while (ConnectionStack.size()>0){
            // std::cout<<"DFSMaze code 2"<<std::endl;
            int per1= ConnectionStack.back().first;
            // std::cout<<"DFSMaze code 3"<<std::endl;
            int per2= ConnectionStack.back().second;
            // std::cout<<"DFSMaze code 4"<<std::endl;
            ConnectionStack.pop_back();
            // std::cout<<"DFSMaze code 5"<<std::endl;
            // std::cout<<per2<<" "<<per1<<" "<<HasVisited<<" "<<MinIdx<<" "<<MaxIdx<<" "<<AdjMatrix<<" "<<func<<" "<<coords<<" "<<riskMatrix_t3<<std::endl;
            DFSMaze(per2,per1,HasVisited,MinIdx,MaxIdx,AdjMatrix,func,coords,riskMatrix_t3);
        }
        std::fill(HasVisited, HasVisited + MaxIdx, false);
    }
}

void PrintConnection(double* AdjMatrix, int in){
    int in2 = in*in;


    int trackid = 0;
    while(trackid<in)
    {
    for (int i = 0+trackid*in; i<in-1+trackid*in;i++){
        std::cout << std::setfill(' ') << std::setw(3) << i<< (((AdjMatrix[i * in2 + i + 1]) ||(AdjMatrix[in2 * (i + 1) + i])) ? "-" : " ");
    }
    std::cout << std::setfill(' ') << std::setw(3) << in-1+trackid*in<<std::endl;
    if (!(trackid+1<in)) break;
    for (int i = 0+trackid*in; i<in+trackid*in;i++){
        std::cout << std::setfill(' ') << std::setw(3)<<((    (AdjMatrix[(i*(in2) + i + in)])||(AdjMatrix[(in2*(i+in) + i)])    )?"|":" ")<<std::string(1, ' ');
    }
    std::cout<<std::endl;

    trackid++;
    }

}

// template <typename T>
// void Task1 (int CurrentIdx, int FromIdx = -1, int MaxIdx=-1, T*AdjMatrix = nullptr, int* coords = nullptr , double* riskMatrix_t3 = nullptr ){//, int* coords = nullptr , double* riskMatrix_t3 = nullptr){
template <typename T>
void Task1 (int CurrentIdx, int FromIdx , int MaxIdx, T*AdjMatrix , int* coords  , double* riskMatrix_t3  ){
    if (FromIdx!=-1){
        if (Debug_bool) std::cout<<AdjMatrix[CurrentIdx*(MaxIdx)+FromIdx]<<std::endl;
        if (AdjMatrix[CurrentIdx*(MaxIdx)+FromIdx]==0){
            // std::cout<<"ENTER";
            AdjMatrix[CurrentIdx*(MaxIdx)+FromIdx] = std::uniform_real_distribution<double>(0.01, 10)(gen);
        }
    }
    ExampleMove2 (CurrentIdx, FromIdx, MaxIdx, AdjMatrix);
    
}

// template <typename T>
// void Task2 (int CurrentIdx, int FromIdx = -1, int MaxIdx=-1, T*AdjMatrix = nullptr, int* coords = nullptr , double* riskMatrix_t3 = nullptr ){//, int* coords = nullptr , double* riskMatrix_t3 = nullptr){
template <typename T>
void Task2 (int CurrentIdx, int FromIdx , int MaxIdx, T*AdjMatrix , int* coords  , double* riskMatrix_t3  ){
    if (FromIdx!=-1){
        // std::cout<<"ENTER1"<<std::endl;
        if (Debug_bool) std::cout<<AdjMatrix[CurrentIdx*(MaxIdx)+FromIdx]<<std::endl;
        if (AdjMatrix[CurrentIdx*(MaxIdx)+FromIdx]==0){
            // std::cout<<"ENTER2"<<std::endl;
            AdjMatrix[CurrentIdx*(MaxIdx)+FromIdx] = std::uniform_real_distribution<double>(0.01, 10)(gen);
            if (coords!=nullptr)
            {
                if (Debug_bool) std::cout<<"ENTER"<<CurrentIdx<<"  "<<std::uniform_int_distribution<int>(0, 3)(gen)<<std::endl;
            // coords[CurrentIdx*100+0] = std::uniform_int_distribution<int>(0, 3)(gen);
            // coords[CurrentIdx*100+1] = std::uniform_int_distribution<int>(0, 3)(gen);
            // coords[CurrentIdx*100+2] = std::uniform_int_distribution<int>(0, 3)(gen);
            coords[CurrentIdx*3+0] = std::uniform_int_distribution<int>(1, 3)(gen);
            coords[CurrentIdx*3+1] = std::uniform_int_distribution<int>(1, 3)(gen);
            coords[CurrentIdx*3+2] = std::uniform_int_distribution<int>(1, 3)(gen);
            
            }
        }
    }
    ExampleMove2 (CurrentIdx, FromIdx, MaxIdx, AdjMatrix);
    
}



// template <typename T>
// void Task3 (int CurrentIdx, int FromIdx = -1, int MaxIdx=-1, T*AdjMatrix = nullptr, int* coords = nullptr , double* riskMatrix_t3 = nullptr ){
template <typename T>
void Task3 (int CurrentIdx, int FromIdx , int MaxIdx, T*AdjMatrix , int* coords  , double* riskMatrix_t3 ){
    if (FromIdx!=-1){
        if (AdjMatrix[CurrentIdx*(MaxIdx)+FromIdx]==0){
            AdjMatrix[CurrentIdx*(MaxIdx)+FromIdx] = std::uniform_real_distribution<double>(0.01, 10)(gen);
            if (coords!=nullptr && riskMatrix_t3!=nullptr){
                riskMatrix_t3[CurrentIdx*(MaxIdx)+FromIdx] = std::uniform_real_distribution<double>(0.01, 10)(gen);

                coords[CurrentIdx*2+0] = std::uniform_int_distribution<int>(1, 3)(gen);
                coords[CurrentIdx*2+1] = std::uniform_int_distribution<int>(1, 3)(gen);
            }
        }
    }
    ExampleMove2 (CurrentIdx, FromIdx, MaxIdx, AdjMatrix);
}

// template <typename T>
// void Task5 (int CurrentIdx, int FromIdx = -1, int MaxIdx=-1, T*AdjMatrix = nullptr, int* coords = nullptr , double* riskMatrix_t3 = nullptr ){
template <typename T>
void Task5 (int CurrentIdx, int FromIdx , int MaxIdx, T*AdjMatrix , int* coords  , double* riskMatrix_t3  ){
    if (FromIdx!=-1){
        if (Debug_bool) std::cout<<"Enter task5"<<std::endl;
        if (AdjMatrix[CurrentIdx]==-1){//AdjMatrix[CurrentIdx*(MaxIdx)+FromIdx]
            if (Debug_bool) std::cout<<"Enter task 5_a"<<std::endl;
            AdjMatrix[CurrentIdx] = 1;
        }
    }
    ExampleMove3 (CurrentIdx, FromIdx, MaxIdx, AdjMatrix);
}

// template <typename T>
// void Task4 (int CurrentIdx, int FromIdx = -1, int MaxIdx=-1, T*AdjMatrix = nullptr, int* coords = nullptr , double* riskMatrix_t3 = nullptr ){
template <typename T>
void Task4 (int CurrentIdx, int FromIdx, int MaxIdx, T*AdjMatrix , int* coords  , double* riskMatrix_t3  ){
    // std::cout<<"Enter Task4"<<std::endl;
    // int Dim = std::sqrt(MaxIdx);
    if (std::uniform_int_distribution<int>(0, 1)(gen)==0)
        AdjMatrix[CurrentIdx]=0; //AdjMatrix[CurrentIdx*(Dim)+FromIdx] = 0;
    else
        AdjMatrix[CurrentIdx]=2;
    ExampleMove4 (CurrentIdx, FromIdx, MaxIdx, AdjMatrix);
    // std::cout<<"Exit Task4"<<std::endl;
}

template void DFSMazeLoop<int>(int, int, int , bool* , int , int , int*, void (*func)(int, int, int, int*, int*, double*) , int*  , double* );

template void DFSMazeLoop<double>(int, int, int , bool* , int , int , double*, void (*func)(int, int, int, double*, int*, double*) , int*  , double* );

//error:void DFSMazeLoop(int, int, int, bool*, int, int, double*, void (*)(int, int, int, int*, double*, double*), int*, double*)



// template <typename T>
template void Task1<double> (int, int, int, double*, int*, double* );

template void Task2<double> (int, int, int, double*, int*, double* );

template void Task3<double> (int, int, int, double*, int*, double* );

template void Task4<int> (int , int  , int , int* , int*   , double*   );

template void Task5<int> (int , int  , int , int* , int*   , double*   );
