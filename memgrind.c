#include "mymalloc.h"
#include <sys/time.h>
#include <stdlib.h>

//helper stack struct for workloads C and D to help keep track of random operations
typedef struct{
  int top;
  unsigned size;
  char ** array; //stack is always static max size of 150, so array based implementation works here
}Stack;

Stack * newStack(unsigned sz){
  Stack * s = (Stack *) malloc(sizeof(Stack));
  s->size = sz;
  s->top = -1;
  s->array = (char **) malloc(s->size * sizeof(char *));
  return s;
}

int isFull(Stack * s){
  return s->top == s->size - 1;
}

int isEmpty(Stack * s){
  return s->top == -1;
}

void push(Stack* s, char * i)
{
  if (isFull(s))
    return;
  s->array[++s->top] = i;
}

char * pop(Stack* s)
{
  if (isEmpty(s))
    return NULL;
  return s->array[s->top--];

}

int main(){
  int mainCounter = 0;
  
  struct timeval aStartTime;
  struct timeval bStartTime;
  struct timeval cStartTime;
  struct timeval dStartTime;
  struct timeval eStartTime;
  struct timeval fStartTime;
  
  struct timeval aEndTime;
  struct timeval bEndTime;
  struct timeval cEndTime;
  struct timeval dEndTime;
  struct timeval eEndTime;
  struct timeval fEndTime;

  double aTime = 0;
  double bTime = 0;
  double cTime = 0;
  double dTime = 0;
  double eTime = 0;
  double fTime = 0;
  
  while(mainCounter < 10){

    //workload A
    gettimeofday(&aStartTime, NULL);
    
    int aCounter = 0;
    while(aCounter < 150){
      char * p =  (char *) malloc(1);
      free(p);
      aCounter++;
    }
    
    gettimeofday(&aEndTime, NULL);
    aTime += (double)(aEndTime.tv_usec - aStartTime.tv_usec) + (double)(aEndTime.tv_sec - aStartTime.tv_sec) * 1000000;
    
    //workload B
    gettimeofday(&bStartTime, NULL);
    
    int bCounter = 0;
    int * bArray[150];
    while(bCounter < 150){
      bArray[bCounter] = (int *) malloc(1);
      bCounter++;
    }
    bCounter = 0;
    while(bCounter < 150){
      free(bArray[bCounter]);
      bCounter++;
    }

    gettimeofday(&bEndTime, NULL);
    bTime += (double)(bEndTime.tv_usec - bStartTime.tv_usec) + (double)(bEndTime.tv_sec - bStartTime.tv_sec) * 1000000;

    //workload C
    gettimeofday(&cStartTime, NULL);

    int cCounter = 0;
    Stack * s = newStack(150);
    while(cCounter < 150){
      int n = rand() % 2; //random number, either 0 or 1, 0 is free, 1 is malloc
      if(n){
	push(s, (char *) malloc(1));
	cCounter++;
      }
      else if(!isEmpty(s))
	free(pop(s));
    }

    while(!isEmpty(s))
      free(pop(s));

    free(s->array);
    free(s);
    
    gettimeofday(&cEndTime, NULL);
    cTime += (double)(cEndTime.tv_usec - cStartTime.tv_usec) + (double)(cEndTime.tv_sec - cStartTime.tv_sec) * 1000000;

    //workload D
    gettimeofday(&dStartTime, NULL);

    int dCounter = 0;
    s = newStack(150);
    while(dCounter < 150){
      int n = rand() % 2; //random number, either 0 or 1, 0 is free, 1 is malloc
      if(n){
	int m = rand() % (64 + 1 - 1) + 1; //random number, anywhere from 1 to 64
	push(s, (char *) malloc(m));
	dCounter++;
      }
      else if(!isEmpty(s))
	free(pop(s));
    }

    while(!isEmpty(s))
      free(pop(s));

    free(s->array);
    free(s);
    
    gettimeofday(&dEndTime, NULL);
    dTime += (double)(dEndTime.tv_usec - dStartTime.tv_usec) + (double)(dEndTime.tv_sec - dStartTime.tv_sec) * 1000000;

    //workload E
    gettimeofday(&eStartTime, NULL);

    int eCounter = 1;
    while(eCounter < 5000 - 2*sizeof(meta)){
      int * p = (int *) malloc(eCounter);
      free(p);
      eCounter++;
    }
    
    gettimeofday(&eEndTime, NULL);
    eTime += (double)(eEndTime.tv_usec - eStartTime.tv_usec) + (double)(eEndTime.tv_sec - eStartTime.tv_sec) * 1000000;

    //workload F
    gettimeofday(&fStartTime, NULL);
    int fCounter = 1;
    s = newStack(100);
    while(fCounter < 100){
      int secondaryCounter  = 0;
      while(secondaryCounter < fCounter){
    	push(s, (char *) malloc(1));
    	secondaryCounter++;
      }
      while(!isEmpty(s)){
    	free(pop(s));
      }
      
      fCounter++;
    }

    free(s->array);
    free(s);
    
    gettimeofday(&fEndTime, NULL);
    fTime += (double)(fEndTime.tv_usec - fStartTime.tv_usec) + (double)(fEndTime.tv_sec - fStartTime.tv_sec) * 1000000;
    
    mainCounter++;
  }

  aTime = aTime/100;
  bTime = bTime/100;
  cTime = cTime/100;
  dTime = dTime/100;
  eTime = eTime/100;
  fTime = fTime/100;
  
  printf("aTime = %f\n", aTime);
  printf("bTime = %f\n", bTime);
  printf("cTime = %f\n", cTime);
  printf("dTime = %f\n", dTime);
  printf("eTime = %f\n", eTime);
  printf("fTime = %f\n", fTime);

  return 1;
}
