#include <getopt.h>
#include <stdlib.h>
#include <unistd.h>
#include <stdio.h>
#include <math.h>
#include <errno.h>
#include <time.h>
#include <string.h>
#include "cache.h"

#define ADDRESS_LENGTH 64  

typedef struct CacheLine
{
    int valid;
    int tag;
    time_t time; 
} CacheLine;

typedef struct CacheSet
{
    struct CacheLine *lines;
} CacheSet;

typedef struct Cache
{
    int indexBits;
    int lineCount;
    int offsetBits;
    int setsLen;   
    CacheSet *sets;
} Cache;

typedef struct CacheStats
{
    int hits;
    int misses;
    int evictions;
} CacheStats;

extern Cache createCache(int s, int E, int b);

extern CacheStats initCacheStats();


extern void preformAccess(Cache *cache, MemoryAccess memAccess, CacheStats *stats, CLOptions options);


extern void printCacheStats(CacheStats stats);
