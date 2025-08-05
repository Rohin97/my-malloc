#ifndef MY_MALLOC_H
#define MY_MALLOC_H

#include <stdlib.h>
#include <stdio.h>

#define malloc(x) mymalloc(x, __FILE__, __LINE__)
#define free(x) myfree(x, __FILE__, __LINE__)

typedef struct _node{
  int isClean; //0 is false, dirty. 1 is true, clean.
  size_t data_size;
  struct _node* next;
} meta;

void * mymalloc(size_t, char *, int);
void divide(meta *, size_t);
void myfree(void *, char *, int);
void join();

void displayList();

#endif
