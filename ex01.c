#include <mpi.h>
#include <stdio.h>

/* *
* Enunciado:
* O processo 0 envia o número 10 para o processo 1, que imprime o valor recebido.
*/

int main (int argc, char** argv) {
  int rank;
  MPI_Init(&argc, &argv);
  MPI_Comm_rank(MPI_COMM_WORLD, &rank);

  if (rank == 0) {
    int num = 10;
    MPI_Send(&num, 1, MPI_INT, 1, 0, MPI_COMM_WORLD);
  } else if (rank == 1) {
    int num;
    MPI_Recv(&num, 1, MPI_INT, 0, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);  
    printf("Valor recebido: %d\n", num);
  }

  MPI_Finalize();
  return 0;
}
