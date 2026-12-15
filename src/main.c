// <-(o-o)->

#include <stdio.h>

#include "lsm.h"

int main() 
{
	printf("Hello, World. This is stump.\n");

	Tuple t_list[] = {
		{ .key = 1, .val = 1 },
		{ .key = 2, .val = 2 },
		{ .key = 3, .val = 3 },
		{ .key = 4, .val = 4 },
	};

	int t_size = 4;

	// new block
	// blocks should create records on ingest
	
	auto block = block_create(t_list, t_size);

	printf("block ptr:  %p\n", block);

	return 0;
}

