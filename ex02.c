#include <mpi.h>
#include <stdio.h>

/* *
* Enunciado:
* Implemente um “ping-pong” entre os processos 0 e 1. O processo 0 envia um número para o 1, que soma 1 e devolve. Repita por 10 rodadas.
*/


int main(int argc, char** argv) {
  int rank;
  MPI_Init(&argc, &argv);
  MPI_Comm_rank(MPI_COMM_WORLD, &rank);

  int num = 0;

  for (int i = 0; i < 10; i++) {
    if (rank == 0) {
      MPI_Send(&num, 1, MPI_INT, 1, 0, MPI_COMM_WORLD);
      MPI_Recv(&num, 1, MPI_INT, 1, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);

      printf("Rodada %d: processo 0 recebeu %d\n", i, num);
      fflush(stdout);
    } else if (rank == 1) {
      MPI_Recv(&num, 1, MPI_INT, 0, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
      num += 1;
      MPI_Send(&num, 1, MPI_INT, 0, 0, MPI_COMM_WORLD);
    }
  }
  
  MPI_Finalize();
  return 0;
}
