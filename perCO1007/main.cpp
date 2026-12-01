#include "main.h"
// #include "Algo.h"
// #include "PathNode.h"
// #include "Testing.h"
#include "PersonalTesting.h"
// bool Debug_Print = true;

int main(){
    std::cout << "Hello World!" << std::endl;

    /////////////////////////////

    

    std::cout<<"--------Task 1--------"<<std::endl<<std::endl;

    const int task1_max = 100;
    double AdjMatrix1[task1_max][task1_max] = {0};
    bool HasVisited1[task1_max];
    DFSMazeLoop<double>(2,0,-1,HasVisited1,0,task1_max,&AdjMatrix1[0][0],Task1<double>);
    
    // for (int i=0;i<task1_max;i++){
    //     for (int j=0;j<task1_max;j++){
    //         std::cout<<std::setw(10)<<AdjMatrix1[i][j]<<" ";
    //     }
    //     std::cout<<std::endl;
    // }


    std::cout<<std::endl<<std::endl<<std::endl<<std::endl<<std::endl<<std::endl;
    std::cout<<"--------Task 2--------"<<std::endl<<std::endl;


    const int task2_max = 100;
    double AdjMatrix2[task2_max][task2_max] = {0};
    bool HasVisited2[task2_max] = {false};
    int coords2[100][3] = {0};
    DFSMazeLoop<double>(2,0,-1,HasVisited2,0,task2_max,&AdjMatrix2[0][0],Task2<double>,&coords2[0][0]);


    // for (int i=0;i<task2_max;i++){
    //     for (int j=0;j<task2_max;j++){
    //         std::cout<<std::setw(10)<<AdjMatrix2[i][j]<<" ";
    //     }
    //     std::cout<<std::endl;
    // }
    // std::cout<<std::endl;
    // std::cout<<std::endl;
    // std::cout<<std::endl;

    // for (int i=0;i<100;i++){
    //     std::cout<<coords2[i][0]<<" "<<coords2[i][1]<<" "<<coords2[i][2]<<" "<<std::endl;
    // }


    std::cout<<std::endl<<std::endl<<std::endl<<std::endl<<std::endl<<std::endl;
    std::cout<<"--------Task 3--------"<<std::endl<<std::endl;

    const int task3_max = 100;
    double AdjMatrix3[task3_max][task3_max] = {0};
    bool HasVisited3[task3_max] = {false};
    int coords3[100][2] = {0};
    double riskMatrix3[100][100] = {0};
    DFSMazeLoop<double>(2,0,-1,HasVisited3,0,task3_max,&AdjMatrix3[0][0],Task3<double>,&coords3[0][0],&riskMatrix3[0][0]);


    // for (int i=0;i<task3_max;i++){
    //     for (int j=0;j<task3_max;j++){
    //         std::cout<<std::setw(10)<<AdjMatrix3[i][j]<<":"<<riskMatrix3[i][j]<<" ";
    //     }
    //     std::cout<<std::endl;
    // }
    // std::cout<<std::endl;
    // std::cout<<std::endl;
    // std::cout<<std::endl;

    // for (int i=0;i<100;i++){
    //     std::cout<<coords3[i][0]<<" "<<coords3[i][1]<<" "<<std::endl;
    // }


    std::cout<<std::endl<<std::endl<<std::endl<<std::endl<<std::endl<<std::endl;
    std::cout<<"--------Task 4--------"<<std::endl<<std::endl;

    const int square_length4 = 100;
    int Matrix_grid4[square_length4][square_length4];
    bool HasVisited4[square_length4*square_length4] = {false};


    std::fill(&Matrix_grid4[0][0],
          &Matrix_grid4[0][0] + square_length4*square_length4,//per*per*per*per
          -1.0);

    for (int i=0;i<(square_length4*square_length4)/3;i++){
        int pera = std::uniform_int_distribution<int>(0, square_length4-1)(gen);
        int perb = std::uniform_int_distribution<int>(0, square_length4-1)(gen);
        if (pera==0&&perb==0)continue;
        Matrix_grid4[pera][perb]=1;
        HasVisited4[pera*square_length4+perb]=true;
    }
    
    // DFSMaze<int> (0,-1,HasVisited,0,per*per,&AdjMatrix[0][0],Task4<int>);
    DFSMazeLoop<int> (1,0,-1,HasVisited4,0,square_length4*square_length4,&Matrix_grid4[0][0],Task4<int>);
    
    // for (int i=0;i<square_length4;i++){//i<per*per
    //     for (int j=0;j<square_length4;j++){
    //         std::cout<<std::setw(10)<<Matrix_grid4[i][j]<<" ";
    //     }
    //     std::cout<<std::endl;
    // }


    std::cout<<std::endl<<std::endl<<std::endl<<std::endl<<std::endl<<std::endl;
    std::cout<<"--------Task 5--------"<<std::endl<<std::endl;


    const int square_length5 = 100;
    // int AdjMatrix[per*per][per*per];
    int Matrix_grid5[square_length5][square_length5] = {0};
    bool HasVisited5[square_length5*square_length5] = {false};


    std::fill(&Matrix_grid5[0][0],
          &Matrix_grid5[0][0] + square_length5*square_length5,//per*per*per*per
          -1.0);
    for (int i=0;i<(square_length5*square_length5/3);i++){
        int pera = std::uniform_int_distribution<int>(0, square_length5-1)(gen);
        int perb = std::uniform_int_distribution<int>(0, square_length5-1)(gen);
        if (pera==0&&perb==0)continue;
        Matrix_grid5[pera][perb]=2;
        HasVisited5[pera*square_length5+perb]=true;
    }
    
    
    DFSMazeLoop<int> (1,0,-1,HasVisited5,0,square_length5*square_length5,&Matrix_grid5[0][0],Task5<int>);
    
    // for (int i=0;i<square_length5;i++){//i<per*per
    //     for (int j=0;j<square_length5;j++){
    //         std::cout<<std::setw(10)<<Matrix_grid5[i][j]<<" ";
    //     }
    //     std::cout<<std::endl;
    // }

    std::cout<<"Reach End";

    
    return 0;
}