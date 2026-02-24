/* matrix summation using OpenMP

   usage with gcc (version 4.2 or higher required):
     gcc -O -fopenmp -o matrixSum-openmp matrixSum-openmp.c 
     ./matrixSum-openmp size numWorkers

*/

#include <omp.h>

double start_time, end_time;

#include <stdio.h>
#define MAXSIZE 10000  /* maximum matrix size */
#define MAXWORKERS 8   /* maximum number of workers */

int numWorkers;
int size; 
double stripSize;
int matrix[MAXSIZE][MAXSIZE];
void *Worker(void *);

/* read command line, initialize, and create threads */
int main(int argc, char *argv[]) {
  int i, j, k, total=0;
  int x, y, x1, y1;

  /* read command line args if any */
  size = (argc > 1)? atoi(argv[1]) : MAXSIZE;
  numWorkers = (argc > 2)? atoi(argv[2]) : MAXWORKERS;
  if (size > MAXSIZE) size = MAXSIZE;
  if (numWorkers > MAXWORKERS) numWorkers = MAXWORKERS;

  omp_set_num_threads(numWorkers);
  
  /* initialize the matrix */
  for (i = 0; i < size; i++) {
      printf("[ ");
	  for (j = 0; j < size; j++) {
      matrix[i][j] = rand()%99;
      	  printf(" %d", matrix[i][j]);
	  }
	  	  printf(" ]\n");
  }

  int min = matrix[0][0];
  int max = min;
  int final_max, final_min;
  

  start_time = omp_get_wtime();
#pragma omp parallel for reduction (+:total) private(j)
  for (i = 0; i < size; i++)
    for (j = 0; j < size; j++){
      total += matrix[i][j];
      #pragma omp critical
      {
      if (matrix[i][j] < final_min){
        final_min = matrix[i][j];
        x = i;
        y = j;
        }
      if (matrix[i][j] > final_max){
        final_max = matrix[i][j];
        x1 = i;
        y1 = j;
        }
      }
    }
// implicit barrier

  end_time = omp_get_wtime();

  printf("the total is %d\n", total);
  printf("the minumum is %d and is in row %d column %d\n", final_min, x+1, y+1);
  printf("the maximum is %d and is in row %d column %d\n", final_max, x1+1, y1+1);
  printf("it took %g seconds\n", end_time - start_time);

}