#include "cachesim.h"



// other variables as needed


/* 
 * this function provides a standard way for your cache
 * simulator to display its final statistics (i.e., hit and miss)
 */ 
void print_summary(int hits, int misses, int evictions)
{
    printf("hits:%d misses:%d evictions:%d\n", hits, misses, evictions);
}

/*
 * print usage info
 */
void print_usage(char* argv[])
{
    printf("Usage: %s [-hv] -s <num> -E <num> -b <num> -t <file>\n", argv[0]);
    printf("Options:\n");
    printf("  -h         Print this help message.\n");
    printf("  -v         Optional verbose flag.\n");
    printf("  -s <num>   Number of set index bits.\n");
    printf("  -E <num>   Number of lines per set.\n");
    printf("  -b <num>   Number of block offset bits.\n");
    printf("  -t <file>  Trace file.\n");
    printf("\nExamples:\n");
    printf("  linux>  %s -s 4 -E 1 -b 4 -t traces/trace01.dat\n", argv[0]);
    printf("  linux>  %s -v -s 8 -E 2 -b 4 -t traces/trace01.dat\n", argv[0]);
    exit(0);
}

/*
 * starting point
 */
Cache createCache(int s, int E, int b)
{
    Cache cache;
    cache.indexBits = s;
    cache.lineCount = E;
    cache.offsetBits = b;
    cache.setsLen = (int)pow(2, s);
    cache.sets = (CacheSet *)malloc(sizeof(CacheSet) * cache.setsLen);  

    for (int i = 0; i < cache.setsLen; i++)
    {
        cache.sets[i].lines = (CacheLine *)malloc(sizeof(CacheLine) * cache.lineCount); 
        for (int j = 0; j < cache.lineCount; j++)
        {
            cache.sets[i].lines[j].valid = 0;
            cache.sets[i].lines[j].tag = 0;
            cache.sets[i].lines[j].time = 0;
        }
    }
    return cache;
}

CacheStats initCacheStats()
{
    CacheStats stats;
    stats.hits = 0;
    stats.misses = 0;
    stats.evictions = 0;
    return stats;
}

int read_write(Cache *cache, MemoryAccess memAccess)
{
    int setIndex = (memAccess.address >> cache->offsetBits) & ((1 << cache->indexBits) - 1); 
    int tag = memAccess.address >> (cache->indexBits + cache->offsetBits);                  

    // Checks if hit and updates the cache line with the new memory access
    for (int i = 0; i < cache->lineCount; i++)
    {

        if (cache->sets[setIndex].lines[i].valid == 1 && cache->sets[setIndex].lines[i].tag == tag) // If valid and tag matches
        {

            cache->sets[setIndex].lines[i].time = clock(); 
            return 1;                                      
        }
    }

    for (int i = 0; i < cache->lineCount; i++)
    {
        if (cache->sets[setIndex].lines[i].valid == 0)
        {
            cache->sets[setIndex].lines[i].valid = 1;
            cache->sets[setIndex].lines[i].tag = tag;
            cache->sets[setIndex].lines[i].time = clock();
            return 0; // Return Miss Value
        }
    }

    // Evicts a line from the cache
    int index = -1;           
    time_t min = __LONG_MAX__; 
    for (int i = 0; i < cache->lineCount; i++)
    {
        if (cache->sets[setIndex].lines[i].time < min)
        {
            index = i;
            min = cache->sets[setIndex].lines[i].time;
        }
    }

    cache->sets[setIndex].lines[index].tag = tag;
    cache->sets[setIndex].lines[index].time = clock();
    return -1; // Return Eviction Value
}

int main(int argc, char* argv[])
{
	// complete your simulator


    // output cache hit and miss statistics
    print_summary(hit_count, miss_count, eviction_count);
    
    // assignment done. life is good!
    return 0;
}
