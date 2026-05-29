#include <stdio.h>
#include <mpi.h>

int main(int argc, char** argv) {
  int rank, size;
  int N = 4;
  int escalar = 2;
  int vetor[4] = {1, 2, 3, 4}; 
  int vetor_resultante[4];     
  int valor_recebido;
  int valor_processado;

  MPI_Init(&argc, &argv);
  MPI_Comm_rank(MPI_COMM_WORLD, &rank);
  MPI_Comm_size(MPI_COMM_WORLD, &size);

  if (size != N) {
    if (rank == 0) {
      printf("Por favor, execute com %d processos.\n", N);
    }
    MPI_Finalize();
    return 0;
  }

  MPI_Scatter(vetor, 1, MPI_INT, &valor_recebido, 1, MPI_INT, 0, MPI_COMM_WORLD);
  valor_processado = valor_recebido * escalar;
  MPI_Gather(&valor_processado, 1, MPI_INT, vetor_resultante, 1, MPI_INT, 0, MPI_COMM_WORLD);

  if (rank == 0) {
    printf("Vetor resultante: ");
    for (int i = 0; i < N; i++) {
      printf("%d ", vetor_resultante[i]);
    }
    printf("\n");
  }

  MPI_Finalize();
  return 0;
}
