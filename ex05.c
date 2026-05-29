#include <mpi.h>
#include <stdio.h>

int main(int argc, char** argv) {
  MPI_Init(&argc, &argv);
  int rank, size;
  MPI_Comm_rank(MPI_COMM_WORLD, &rank);
  MPI_Comm_size(MPI_COMM_WORLD, &size);
  int send_data[size], recv_data, gathered[size];

  if (rank == 0)
    for (int i = 0; i < size; i++) send_data[i] = i + 1;

  MPI_Scatter(send_data, 1, MPI_INT, &recv_data, 1, MPI_INT, 0, MPI_COMM_WORLD);

  printf("Processo %d recebeu %d\n", rank, recv_data);

  MPI_Finalize();
  return 0;
}
