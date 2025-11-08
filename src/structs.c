

typedef struct {
    char name[10];
    int start;
    int size;
    int isFree; // 0 not free, 1 free
} MemoryBlock;
