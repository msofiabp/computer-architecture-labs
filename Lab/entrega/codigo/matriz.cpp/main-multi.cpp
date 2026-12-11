#include <iostream>
#include <cassert>
#include <sys/types.h>
#include <sys/stat.h>
#include <fstream>
#include <string>
#include <cstring>
#include <chrono>
#include <omp.h>
#include <rural-mat.hpp>
using namespace std;
/**
 *
 * Multiplica duas matrizes;.
 * @param *C Matriz com o resultado A * B.
 * @param *A Matriz A.
 * @param *B Matriz B.
 * @return Quantidade de bytes lidos;
 *
 * */
void matrix_multi(stMatrix *  __restrict__ C,
                  stMatrix *  __restrict__ A,
                  stMatrix *  __restrict__ B){
    for (int j = 0; j < C->m; j++){
        for (int i = 0; i < C->n; i++){
            double c = 0.0f;
            for (int jA = 0; jA < A->n; jA++){
                int ak = j * A->n + jA;
                int bk = jA * B->n + i;
                c += A->vetor[ak] * B->vetor[bk];
            }//for (int jA = j; jA < A->m; jA++){

            int ck = j * C->n +  i;
            C->vetor[ck] = c;
        }//end-for (int j = 0; j < mLattice->height; j++){

    }//end-void InitRandness(tpLattice *mLattice, float p){

}

void help (void);
int main (int ac, char **av){
    unsigned long mem = 0;
    stMatrix      A,
                  B,
                  C;

    if (ac == 1){
        help();
        return EXIT_SUCCESS;
    }

    string filename_matrix_A = av[1],
           filename_matrix_B = av[2],
           filename_matrix_C = av[3];
    bool show             = stoi(av[4]);

    auto start_time = std::chrono::high_resolution_clock::now();
    cout << endl << "Multiplicação de matrizes" << endl;
    cout << "Matrizes:" << endl;
    cout << "\t A - arquivo: " << filename_matrix_A << endl;
    cout << "\t B - arquivo: " << filename_matrix_B << endl;
    cout << "\t C - arquivo: " << filename_matrix_C << endl;

    loadBinary(&A, filename_matrix_A);
    loadBinary(&B, filename_matrix_B);

    C.m = A.m;
    C.n = B.n;

    assert(posix_memalign(reinterpret_cast <void**>(&C.vetor), ALING, C.m *  C.n * sizeof(double)) == 0);

   
    memset(C.vetor, 0x00,  C.m *  C.n * sizeof(double));
    mem =  (A.m *  A.n + B.m *  B.n + C.m *  C.n) * sizeof(double);
    cout << "Total de memória usada: " << (mem / 1048576) << " Mbytes" << endl;

    matrix_multi(&C, &A, &B);
    if (show){
        cout << "Matrizes" << endl;
        cout << "A:" << endl;
        print2Console(&A);
        cout << "B:" << endl;
        print2Console(&B);
        cout << "C:" << endl;
        print2Console(&C);

    }

    print2Binary(&C, filename_matrix_C);
    free(A.vetor);
    free(B.vetor);
    free(C.vetor);


    auto stop_time = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> total_time = stop_time - start_time;
    cout << "\tTempo total de execução: " << total_time.count() << endl;

   return EXIT_SUCCESS;
}

void help (void){
    cout << "Programa para multiplicar 2 matrizes" << endl;
    cout << "Exemplo: " << endl;

    cout << "\t./multi-mat-cpu.exec r3x5.bin r5x3.bin C.bin" << endl;
    cout << "\t                        |-------|--------|-------------------> arquivo binário com as matrizes A, B e C" << endl;
}