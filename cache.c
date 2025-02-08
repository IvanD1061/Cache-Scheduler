#include "cache.h"

static MemOperation parse_operation(char op_char)
{
    switch (op_char)
    {
    case 'I':
        return INSTRUCTION_LOAD;
    case 'L':
        return DATA_LOAD;
    case 'S':
        return DATA_STORE;
    case 'M':
        return DATA_MODIFY;
    default:
        printf("Unknown operation: %c\n", op_char);
        return NONE;
    }
}

void print_memAccess(MemoryAccess operation)
{
    switch (operation.operation)
    {
    case INSTRUCTION_LOAD:
        printf("I");
        break;
    case DATA_LOAD:
        printf("L");
        break;
    case DATA_STORE:
        printf("S");
        break;
    case DATA_MODIFY:
        printf("M");
        break;
    default:
        printf("Unknown operation");
    }

    printf(" " F_ADDRESS ","
           "%d ",
           operation.address, operation.size);
}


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
