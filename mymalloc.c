#include "mymalloc.h"
#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>

static char myblock[5000]; //static memory being declared initially
meta * header = (void *) myblock; //pointer to head of static memory for linked list functions


void * mymalloc(size_t size, char * file, int line){
  if(size >= (long)(5000-sizeof(meta))){
    printf("malloc error: file %s line %d \n attempting to allocate more memory than static memory avaiable\n", file, line);
    return NULL;
  }
  meta * curr;
  void * userSpace = NULL;

  //initialize the initial free block
  if(!(header->data_size)){ //should only run when data_size is 0, i.e. initial run of mymalloc
    header->isClean = 1;
    header->data_size = 5000-sizeof(meta);
    header->next = NULL;
  }

  //iterate through the blocks of the linked list to find a free block with enough memory to fit size
  curr = header;
  while(((curr->data_size < size) || (curr->isClean == 0)) && (curr != NULL)){
    curr = curr->next;
  }
  if(curr == NULL){//case where you reach end of list
    printf("malloc error: file %s line %d cannot allocated memory for %p\n reached end of static memory, all cells too full\n", file, line, curr);
    displayList();
    return NULL;
  }
  
  else if(curr->data_size == size){//case where you find the exact free memory space as size, return that block
    curr->isClean = 0;
    userSpace = (void *) curr + sizeof(meta);//this gets us to the data past the meta-data block
    return userSpace;
  }
  else if(curr->data_size > size){//case where the free space is more than required. divide into the exact block to return and the rest is separated
    divide(curr, size);
    userSpace = (void *) curr + sizeof(meta);//this gets us to the data past the meta-data block
    return userSpace;
  }
  else{//case where there is not enough free space
    printf("malloc error: file %s line %d \n insufficient static memory for malloc \n", file, line);
    displayList();
    return NULL;
  }
}

//helper function for dividing the block with more than enough free space into exact block
void divide(meta * exactBlock, size_t size){
  
  meta *newBlock = (void *) ((void*)exactBlock + size + sizeof(meta));

  newBlock->data_size = exactBlock->data_size - size - sizeof(meta);
  newBlock->isClean = 1;
  newBlock->next = exactBlock->next;
    
  exactBlock->next = newBlock;
  exactBlock->data_size = size;
  exactBlock->isClean = 0;

  
}

void myfree(void * ptr, char * file, int line){
  if(ptr == NULL){
    printf("free error: file %s line %d \n pointer %p is NULL\n", file, line, ptr);
  }
  if(((void *)myblock <= ptr) && (ptr < (void *)(myblock + 5000))) { //check that ptr is within myblock by checking memory address is within bounds of myblock
    meta * curr = ptr - sizeof(meta); //setting curr to beginning of meta-data block
    meta * temp = header;
    while(temp != NULL){
      if(temp == curr) break;
      temp = temp->next;
    }

    if(temp == NULL){
      printf("free error: file %s line %d \n pointer %p does not point to address allocated by malloc, did you pass a pointer + a value?\n", file, line, curr);
      displayList();
      return;
    }
    
    if(curr->isClean == 0) {
      curr->isClean = 1;
      join();
    }
    else{
      printf("free error: file %s line %d \n pointer %p has not been allocated yet or has not been allocated since last free \n", file, line, curr);
      displayList();
    }
  }
  else{
    printf("free error: file %s line %d \n pointer %p location outside of static memory, pointer may have been allocated outside malloc, or free may have been passed non-pointer variable \n", file, line, ptr);
    displayList();
  }
}

//helper function for joining blocks that have been freed into one congruent block
void join() {
  
  meta * curr;
  curr = header;
  while(curr != NULL && curr->next != NULL) {
    if(curr->isClean == 1 && curr->next->isClean == 1) {
      curr->data_size += (curr->next->data_size) + sizeof(meta);
      curr->next = curr->next->next;
      continue;
    }
    curr = curr->next;
  }
}

void displayList(){
  meta * temp = header;
  printf("header: %p\n", myblock);
  printf("end: %p\n", (void *) (myblock + 5000));
  while(temp!= NULL){
    printf("memory address: %p\n", temp);
    printf("isClean: %d\n", temp->isClean);
    printf("data_size: %ld\n", (long) temp->data_size);
    temp = temp->next;
  }
}
