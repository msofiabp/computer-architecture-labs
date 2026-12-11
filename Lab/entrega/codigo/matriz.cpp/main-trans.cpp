#include <iostream>
#include <iomanip>
#include <cassert>
#include <fstream>
#include <string>
#include <cstring>
#include <cstdio>
#include <omp.h>
#include <rural-mat.hpp>
#include <chrono>

using namespace std;
void matrix_trans(stMatrix *B, stMatrix *A){
    for (int j = 0; j < B->m; j++){
        for (int i = 0; i < B->n; i++){
            int q = j * B->n + i;
            int p = i * A->n + j;
            
            B->vetor[q] = A->vetor[p];
        }//end-for (int j = 0; j < mLattice->height; j++){
    }//end-void InitRandness(tpLattice *mLattice, float p){
}


void help (void);
int main (int ac, char **av){
    unsigned long mem = 0;
     
    stMatrix A,
             B;
    if (ac == 1){
        help();
        return EXIT_SUCCESS;        
    }

    
    string filename = av[1];
    string filename_transp = av[2];
    bool show = stoi(av[3]);
    
    auto start_time = std::chrono::high_resolution_clock::now();
    cout << endl << "Matriz transposta" << endl;
    loadBinary(&A, filename);

    B.m = A.n;
    B.n = A.m;
    cout << B.m << "," << B.n << endl;
    assert(posix_memalign(reinterpret_cast <void**>(&B.vetor), ALING, B.m *  B.n * sizeof(double)) == 0);
    bzero(B.vetor, B.m * B.n * sizeof(double));
    mem =  (A.m *  A.n + B.m *  B.n) * sizeof(double);
    cout << "Total de memória usada: " << (mem / 1048576) << " Mbytes" << endl;


    matrix_trans(&B, &A);
    print2Binary(&B, filename_transp);

    cout << endl;
    if (show){
        print2Console(&B);

    }
 


    free(B.vetor);
    free(A.vetor);
     
    auto stop_time = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> total_time = stop_time - start_time;
    cout << "\tTempo total de execução: " << total_time.count() << endl;

    return EXIT_SUCCESS;
}
void help (void){
    cout << "Programa exibir uma matriz" << endl;
    cout << "Exemplo: " << endl;

    cout << "\t./trans-mat.exec r4x5.bin saida.bin 1" << endl;
    cout << "\t                 |          |-------|----> Mostra a saída " << endl;
    cout << "\t                 |          |------------> Arquivo de saídas com a matriz transposta " << endl;
    cout << "\t                 |-----------------------> Arquivo com a matriz origianl " << endl;

}
