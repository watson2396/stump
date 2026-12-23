// <-(o-o)->

#include <stdio.h>

#include "lsm.h"

int main() 
{
	printf("Hello, World. This is stump.\n");

	int t_size = 4;
	Tuple t_list[] = {
		{ .key = 1, .val = 1 },
		{ .key = 2, .val = 2 },
		{ .key = 3, .val = 3 },
		{ .key = 4, .val = 4 },
	};

	printf("Print check tuple list\n");
	for (int i = 0; i < t_size; i++)
	{
		printf("tuple key: %u, val: %u \n", t_list[i].key, t_list[i].val);
	}

	// new block
	// blocks should create records on ingest
	auto block = block_create(t_list, t_size);
	if (block == nullptr)
	{
		perror("block nullptr\n");
	}

	printf("block ptr: %p, block id: %lu, block record count: %u \n", block, block->block_id, block->records_count_curr);
	for (uint8_t i = 0; i < t_size; i++)
	{
		auto r = block->records[i];
		printf("record { seq: %lu, ts: %ld, tuple { key: %u, tuple value: %u } }\n", r->record_seq, r->record_ts, r->tuple.key, r->tuple.val);
	}

	block_destroy(block);

	return 0;
}

