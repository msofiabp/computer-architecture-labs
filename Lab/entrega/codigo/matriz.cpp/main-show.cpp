#include <iostream>
#include <iomanip>
#include <cassert>
#include <fstream>
#include <string>
#include <cstring>
#include <cstdio>
#include <rural-mat.hpp>


using namespace std;
void help (void){
    cout << "Programa exibir uma matriz" << endl;
    cout << "Exemplo: " << endl;

    cout << "\t./show-mat.exec r10x5.bin " << endl;
    cout << "\t                 |-----> Arquivo binário com a matriz que será exibida " << endl;

}
//apt install libfmt-dev
/*
 *  ./generate-mat-cpu.exec 10 10 1 r10x10.bin -> random
 * ./generate-mat-cpu.exec 10 10 0 i10x10.bin -> matriz identidade
 *
 */
int main (int ac, char **av){
    stMatrix A;
    if (ac != 2){
        help();
        return EXIT_SUCCESS;
    }
    string filename = av[1];
    cout << endl << "Matriz: " ;
    loadBinary(&A, filename);
    cout << "(" << A.m << "," << A.n << ")" << endl;
    cout << endl;
    print2Console(&A);
    
    free(A.vetor);
    return EXIT_SUCCESS;
}
