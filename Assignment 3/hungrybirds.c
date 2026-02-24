
#ifndef _REENTRANT
#define _REENTRANT
#endif
#include <stdio.h>
#include <stdlib.h> 
#include <pthread.h>
#include <semaphore.h>
#include <stdbool.h>
#include <unistd.h>
#define SHARED 1
#define W 20


int wormsLeft = W;
int numBabyBirds;

void *parentBird(void *);  /* the two threads */
void *babyBird(void *);

sem_t *empty, *full; /* the global semaphores */
const char sem_name_empty[] = "./empty";
const char sem_name_full[] = "./full";


/* main() -- read command line and create threads, then
             print result when the threads have quit */

int main(int argc, char *argv[]) {
  /* thread ids and attributes */
  pthread_t pid;
  
  numBabyBirds = atoi(argv[1]);
  pthread_t consumer_id[numBabyBirds];
  pthread_attr_t attr;

  long i;

  empty = sem_open(sem_name_empty, O_CREAT, 0644, 0);
  full = sem_open(sem_name_full, O_CREAT, 0644, 0);

  for (int i = 0; i < W; i++){
    sem_post(full);
  }
  
  if(empty == (void*)-1){
   perror("sem_open failure");
   exit(1);
 }
  printf("main started\n");

  pthread_attr_init(&attr);
  // create the parent bird thread 
  pthread_create(&pid, &attr, parentBird, (void *) NULL);
  // create threads for baby birds 
  for (i = 0; i < numBabyBirds; i++) {
    pthread_create(&consumer_id[i], &attr, babyBird, (void *) i);
    }
  // join baby bird threads
  for (i = 0; i < numBabyBirds; i++) {
    pthread_join(consumer_id[i], NULL);
    }
  pthread_join(pid, NULL);

  sem_close(empty);
  sem_close(full);
  printf("main done\n");
}

/* deposit 1, ..., numIters into the dish buffer */
void *parentBird(void *arg) {
    printf("Parent bird created\n");
    while (1) {
        sem_wait(empty); // waits until the dish is empty
        printf("The dish is empty! \n");

        wormsLeft = W;

        for (int i = 0; i < W; i++) {
            sem_post(full);
        }
        printf("The dish is refilled! \n");

    }
}

/* fetch numIters items from the buffer and sum them */
void *babyBird(void *arg) {
    long myid = (long) arg;

    //printf("Baby bird  %d (pthread id %d) has started\n", myid, pthread_self());

    printf("Baby bird %ld (pthread is %d) created!\n", myid, pthread_self());

    while (1) {
        sem_wait(full);

        printf("Baby bird %ld is eating a worm\n", myid);
        wormsLeft--;
        printf("The number of worms left is: %d\n", wormsLeft);
        if (wormsLeft == 0){
            sem_post(empty);
        }  

        sleep(1);
    }
}