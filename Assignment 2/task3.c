
#include <omp.h>

double start_time, end_time;

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAXWORKERS 8   /* maximum number of workers */
#define MAX_WORDS 25143
#define MAX_LEN 100

int numWorkers;

/* palindrome function */
int is_palindrome(const char *word){
    int len = strlen(word);
    for (int i = 0; i < len/2; i++){
        if (word[i] != word[len - i - 1]){
            return 0;
        }
    }
    return 1;
}
void reverse_word(const char *word, char *reversed){
    int len = strlen(word);
    for (int i = 0; i < len; i++){
        reversed[i] = word[len-i-1];
    }
    reversed[len] = '\0';
}

/* read command line, initialize, and create threads */
int main(int argc, char *argv[]) {
  int i, j;

  /* read command line args if any */
  numWorkers = (argc > 1)? atoi(argv[1]) : MAXWORKERS;
  if (numWorkers > MAXWORKERS) numWorkers = MAXWORKERS;

  omp_set_num_threads(numWorkers); 

  /* read from the file and put words into array */
  char words[MAX_WORDS][MAX_LEN];
  FILE* file = fopen("words.txt", "r");
  int line = 0;
  while (fgets(words[line], MAX_LEN, file) && line < MAX_WORDS){
    words[line][strcspn(words[line], "\n")] = '\0';
    line++;
  }
  
  /* fclose(file);
  for (i = 0; i < line; i++){
    printf("%s\n", words[i]);
  } */

  // open file for writing palindromes
  FILE *outputFile = fopen("palindromes.txt", "w");
  
double start_time = omp_get_wtime();

#pragma omp parallel
{
    #pragma omp for 
    for (i = 0; i < line; i++){
        if (is_palindrome(words[i])){
            #pragma omp critical
            {
                fprintf(outputFile, "Palindrome: %s\n", words[i]);
            }
        }
    }

    #pragma omp for schedule(dynamic) private(j)
    for ( i = 0; i < line; i++){
        char reversed[MAX_LEN];
        reverse_word(words[i], reversed);
        
        for (j = i + 1; j < line; j++){
            if(i != j && strcmp(reversed, words[j]) == 0){
                #pragma omp critical
                {
                    fprintf(outputFile, "Semordnilap: %s <--> %s\n", words[i], reversed);
                }
            }
        }
    }
    
}
end_time = omp_get_wtime();
printf("it took %g seconds\n", end_time - start_time);

fclose(outputFile);

exit(0);
}
