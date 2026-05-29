#include <mpi.h>
#include <stdio.h>

int main(int argc, char** argv) {
  MPI_Init(&argc, &argv);
  int rank, size;
  MPI_Comm_rank(MPI_COMM_WORLD, &rank);
  MPI_Comm_size(MPI_COMM_WORLD, &size);

  if (rank == 0) {
    int recv;
    for (int i = 0; i < size/2; i++) {
      MPI_Recv(&recv, 1, MPI_INT, MPI_ANY_SOURCE, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
      printf("Valor recebido: %d", recv);
    }
  } else if (rank % 2 == 0) {
    int send = rank + 1;
    MPI_Send(&send, 1, MPI_INT, 0, 0, MPI_COMM_WORLD);
  }
  
  MPI_Finalize();
  return 0;
}
