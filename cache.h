#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <stdlib.h>
#include <getopt.h> 
#include "cachesim.h"
#ifdef __APPLE__
#define int64 long long
#elif __windows__
#define int64 long long
#else
#define int64 long
#endif
#ifdef __APPLE__
#define F_ADDRESS "%llx"
#else
#define F_ADDRESS "%lx"
#endif



typedef enum
{
    INSTRUCTION_LOAD, // 'I' - Instruction load
    DATA_LOAD,        // 'L' - Data load
    DATA_STORE,       // 'S' - Data store
    DATA_MODIFY,      // 'M' - Data modify (load followed by store)
    NONE              // - Used to indicate end of file or last operation
} MemOperation;

typedef struct
{
    MemOperation operation; // Type of memory operation
    int64 address;          // Memory address 64 bits
    int size;               // Size     
} MemoryAccess;

typedef struct
{
    int opt;
    int s;
    int E;
    int b;
    char tracefile[64];
    int verbose;
    int err;
} CLOptions;