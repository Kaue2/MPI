#include <mpi.h>
#include <stdio.h>

int main(int argc, char** argv) {
  int rank;
  MPI_Init(&argc, &argv);
  MPI_Comm_rank(MPI_COMM_WORLD, &rank);

  if (rank == 0) {
    int vec[5] = {1, 2, 3, 4, 5}; 
    MPI_Send(vec, 5, MPI_INT, 1, 0, MPI_COMM_WORLD);
  } else if (rank == 1) {
    int vec[5];
    MPI_Recv(vec, 5, MPI_INT, 0, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
    printf("Processo 1 recebeu: ");
    for (int i = 0; i < 5; i++) {
      printf("%d ", vec[i]);
    }
  }

  MPI_Finalize();
  return 0;
}
