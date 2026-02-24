
#ifndef _REENTRANT 
#define _REENTRANT 
#endif 
#include <pthread.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <time.h>
#include <sys/time.h>
#define MAXSIZE 10000  /* maximum matrix size */
#define MAXWORKERS 10   /* maximum number of workers */

pthread_mutex_t mutex;  /* mutex lock for the barrier */
pthread_cond_t go;        /* condition variable for leaving */
int numWorkers;           /* number of workers */ 

int global_total;
int global_min;
int global_max;
int x, y, x1, y1;

/* timer */
double read_timer() {
    static bool initialized = false;
    static struct timeval start;
    struct timeval end;
    if( !initialized )
    {
        gettimeofday( &start, NULL );
        initialized = true;
    }
    gettimeofday( &end, NULL );
    return (end.tv_sec - start.tv_sec) + 1.0e-6 * (end.tv_usec - start.tv_usec);
}

double start_time, end_time; /* start and end times */
int size, stripSize;  /* assume size is multiple of numWorkers */
int sums[MAXWORKERS]; /* partial sums */
int matrix[MAXSIZE][MAXSIZE]; /* matrix */

void *Worker(void *);

/* read command line, initialize, and create threads */
int main(int argc, char *argv[]) {
  int i, j;
  long l; /* use long in case of a 64-bit system */
  pthread_attr_t attr;
  pthread_t workerid[MAXWORKERS];

  /* set global thread attributes */
  pthread_attr_init(&attr);
  pthread_attr_setscope(&attr, PTHREAD_SCOPE_SYSTEM);

  /* initialize mutex and condition variable */
  pthread_mutex_init(&mutex, NULL);
  pthread_cond_init(&go, NULL);

  /* read command line args if any */
  size = (argc > 1)? atoi(argv[1]) : MAXSIZE;
  numWorkers = (argc > 2)? atoi(argv[2]) : MAXWORKERS;
  if (size > MAXSIZE) size = MAXSIZE;
  if (numWorkers > MAXWORKERS) numWorkers = MAXWORKERS;
  stripSize = size/numWorkers;

  /* initialize the matrix */
  for (i = 0; i < size; i++) {
	  for (j = 0; j < size; j++) {
          matrix[i][j] = rand()%99;
	  }
  }
  global_min = matrix[0][0];
  global_max = matrix[0][0];
  global_total = 0, x = 0, y = 0, x1 = 0, y1 = 0;

  /* print the matrix */
#ifdef DEBUG
  for (i = 0; i < size; i++) {
	  printf("[ ");
	  for (j = 0; j < size; j++) {
	    printf(" %d", matrix[i][j]);
	  }
	  printf(" ]\n");
  }
#endif

  /* do the parallel work: create the workers */
  start_time = read_timer();
  for (l = 0; l < numWorkers; l++)
    pthread_create(&workerid[l], &attr, Worker, (void *) l);

    /* join threads when worker thread is finished*/
  for (l = 0; l < numWorkers; l++) {
    pthread_join(workerid[l], NULL);
  }
  /* get end time */
    end_time = read_timer();
    /* print results */
    printf("The total is %d\n", global_total);
    printf("The minimum is %d and is in row %d column %d\n" , global_min, x+1, y+1);
    printf("The maximum is %d and is in row %d column %d\n" , global_max, x1+1, y1+1);
    printf("The execution time is %g sec\n", end_time - start_time);

}
/* Each worker sums the values in one strip of the matrix.
   After a barrier, worker(0) computes and prints the total */
void *Worker(void *arg) {
  long myid = (long) arg;
  int local_total, local_min[3], local_max[3], i, j, first, last;

#ifdef DEBUG
  printf("worker %d (pthread id %d) has started\n", myid, pthread_self());
#endif

  /* determine first and last rows of my strip */
  first = myid*stripSize;
  last = (myid == numWorkers - 1) ? (size - 1) : (first + stripSize - 1);

  /* sum values in my strip */
  local_total = 0;
  local_min[0] = matrix[first][0];
  local_max[0] = local_min[0];
  for (i = first; i <= last; i++) {
    for (j = 0; j < size; j++){
      local_total += matrix[i][j];
      if (matrix[i][j] < local_min[0]){
        local_min[0] = matrix[i][j];
        local_min[1] = i;
        local_min[2] = j;
        }
      if (matrix[i][j] > local_max[0]){
        local_max[0] = matrix[i][j];
        local_max[1] = i;
        local_max[2] = j;
        }
    }
  }
  pthread_mutex_lock(&mutex); // lock the mutex

  global_total += local_total; // update global total

  if (local_min[0] < global_min)
    global_min = local_min[0];
    x = local_min[1];
    y = local_min[2];

  if (local_max[0] > global_max)
    global_max = local_max[0];
    x1 = local_max[1];
    y1 = local_max[2];

  pthread_mutex_unlock(&mutex); // unlock the mutex
  }
