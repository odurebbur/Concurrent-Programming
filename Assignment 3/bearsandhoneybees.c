/* a simple parentBird/babyBird using semaphores and threads

   usage on MacOS:
     gcc thisfile.c -lpthread 
     a.out numIters

*/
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
#define H 20

// honeypot is initially full 
int HoneyPot = 0;
int numHoneybees;

void *Bear(void *);  /* the two threads */
void *Honeybees(void *);

sem_t *empty, *full; /* the global semaphores */
const char sem_name_empty[] = "./empty";
const char sem_name_full[] = "./full";


/* main() -- read command line and create threads, then
             print result when the threads have quit */

int main(int argc, char *argv[]) {
  /* thread ids and attributes */
  pthread_t pid;
  
  numHoneybees = atoi(argv[1]);
  pthread_t producer_id[numHoneybees];
  pthread_attr_t attr;

  long i;

  empty = sem_open(sem_name_empty, O_CREAT, 0644, 0);

  full = sem_open(sem_name_full, O_CREAT, 0644, 0);

  sem_post(empty);


  
  if(empty == (void*)-1){
   perror("sem_open failure");
   exit(1);
 }
  printf("main started\n");

  pthread_attr_init(&attr);

  // create the bear thread 
  pthread_create(&pid, &attr, Bear, (void *) NULL);
  // create threads for honeybees 
  for (i = 0; i < numHoneybees; i++) {
    pthread_create(&producer_id[i], &attr, Honeybees, (void *) i);
    }
  // join honeybee threads
  for (i = 0; i < numHoneybees; i++) {
    pthread_join(producer_id[i], NULL);
    }
  pthread_join(pid, NULL);

  sem_close(empty);
  sem_close(full);
  printf("main done\n");
}

/* deposit 1, ..., numIters into the dish buffer */
void *Bear(void *arg) {
    printf("A big bear appears!!!\n");
    while (1) {
        sem_wait(full); // waits until the dish is full
        printf("The dish is full! \n");

        // bear eats all the honey, so honeypot is now empty
        HoneyPot = 0;

        printf("The bear ate all the honey! \n");
        sem_post(empty);
    }
}

/* fetch numIters items from the buffer and sum them */
void *Honeybees(void *arg) {
    long myid = (long) arg;

    printf("Honeybee %ld (pthread is %ld) appears!\n", myid, pthread_self());

    while (1) {
        sem_wait(empty);

        printf("Honeybee %ld has gathered some honey\n", myid);
        HoneyPot++;
        printf("There are %d grams of honey in the honeypot\n", HoneyPot);
        if (HoneyPot == H){
            sem_post(full);
        }  else {
            sem_post(empty);
        }
        sleep(1);
    }
}