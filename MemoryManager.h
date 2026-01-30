#ifndef MEMORYMANAGER_H
#define MEMORYMANAGER_H
#include <iostream>
#include <fstream>
#include <cstring>
#include <vector>
#include <climits>
#include <algorithm>
#include <list>
#include <functional>
#include <cmath>
#include <stdlib.h>
#include <unistd.h>
using namespace std;

struct Hole{
    Hole *next;
    int start;
    int length;
    bool isHole;

    Hole(int start, int length, bool isHole);
};

class MemoryManager {
public:
	MemoryManager(unsigned wordSize, std::function<int(int, void*)> allocator);
	~MemoryManager();

	void initialize(size_t sizeInWords);
	void shutdown();
	void *allocate(size_t sizeInBytes);
	void free(void *address);
	void setAllocator(std::function<int(int, void*)> allocator);
	int dumpMemoryMap(char *filename);
	void *getList();
	void *getBitmap();
	unsigned getWordSize();
	void *getMemoryStart();
	unsigned getMemoryLimit();

private:
	unsigned wordSize;
	std::function<int(int, void*)> allocator;
	void *memoryBlock;
	size_t memoryBlockSize;
	Hole *head;
};

int bestFit(int sizeInWords, void *list);
int worstFit(int sizeInWords, void *list);

#endif
