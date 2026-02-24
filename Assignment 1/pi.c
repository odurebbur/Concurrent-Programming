#ifndef _REENTRANT 
#define _REENTRANT 
#endif 
#include <pthread.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <time.h>
#include <sys/time.h>
#include <math.h>

int np;
int DEFAULT_NP = 2;
double epsilon;
double DEFAULT_EPSILON = 0.00001;
int nextSection = 0;
double global_result;

pthread_mutex_t mutex;  /* mutex lock for the barrier */
pthread_cond_t go;        /* condition variable for leaving */


void *Worker(void *);

// f(x) function to find y coordinate 
double f(double x){
    return sqrt(1 - (x * x));
}

// adaptive quadrature method 
double quad(double l, double r, double fl, double fr, double area){
    double m = (l+r)/2;
    double fm = f(m);
    double larea = (fl+fm)*(m-l)/2;
    double rarea = (fm+fr)*(r-m)/2;

    if (fabs((larea+rarea)-area) > epsilon){
        larea = quad(l, m, fl, fm, larea);
        rarea = quad(m, r, fm, fr, rarea);
    }
    return (larea + rarea);
    }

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


int main(int argc, char *argv[]) {
    np = (argc > 1) ? atoi(argv[1]): DEFAULT_NP;
    epsilon = (argc > 2) ? atof(argv[2]) : DEFAULT_EPSILON;

    long l; /* use long in case of a 64-bit system */
    pthread_attr_t attr;
    pthread_t workerid[np];

    /* set global thread attributes */
    pthread_attr_init(&attr);
    pthread_attr_setscope(&attr, PTHREAD_SCOPE_SYSTEM);

    /* initialize mutex and condition variable */
    pthread_mutex_init(&mutex, NULL);
    pthread_cond_init(&go, NULL);
    
    /* create the workers */
    start_time = read_timer();
    global_result = 0;
    for (l = 0; l < np; l++)
        pthread_create(&workerid[l], &attr, Worker, (void *) l);
    
    /* join threads when worker thread is finished*/
    for (l = 0; l < np; l++) {
        pthread_join(workerid[l], NULL);
    }
    end_time = read_timer();
    double pi = global_result * 4;


    printf("The value of pi is %.15f\n", pi);
    printf("The execution time is %g sec\n", end_time - start_time);
}

void *Worker(void *arg){
    long myid = (long) arg;
    double a = (double)myid / np;
    double b = (double)(myid+1)/np;

    #ifdef DEBUG
    printf("worker %d (pthread id %d) has started\n", myid, pthread_self());
    #endif

    double fa = f(a);
    double fb = f(b);
    double area = quad(a, b, fa, fb, ((fa + fb)*(b-a))/2);

    pthread_mutex_lock(&mutex);
    global_result += area;
    pthread_mutex_unlock(&mutex);

    return NULL;
}
