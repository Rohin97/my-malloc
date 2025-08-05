CS 214: Build a better malloc
Rohin Gupta

General design:

Linked list paradigm of static memory storage
Nodes contain metadata about static posters that can be used to manipulate memory later
mymalloc uses helper function divide to help split memory into regions of clean and dirty cells when handling use of malloc’ing pointers whose sizes do not exactly fit in preexisting memory cells
uses “first free” algorithm to select blocks of memory to allocate, by linearly scanning until block of memory that s big enough and free is reached.
myfree uses helper function join to help merge adjacent clean memory regions into larger coalesced memory regions to increases efficiency of algorithms.
linear coalescence instead of immediate to maximize efficiency of space usage of expensive dynamic memory
handles generalized cases of different size pointers very well.

World observations:

Sample memgrind runtime un ms:

aTime = 0.9300

bTime = 16.8000

cTime = 5.1600

dTime = 5.2800

eTime = 31.6100

fTime = 363.9300

As we can see, the least taxing operations is the operation of repeatedly, malloc’ing and freeing an individual cell. The most would be our custom stack-based stress tests. Interestingly, when dealing with smaller consecutive pushes and pops, stack based work actually seems to be less taxing than array based work. Additionally, it is possible for dTime to be almost equal to cTime in many cases due to the nature of the random number generation process being slightly skewed by modulus not being perfect way to generate random numbers.