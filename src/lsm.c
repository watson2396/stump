// <-(o-o)->
#include <stdint.h>
#include <stdlib.h>
#include <stdio.h>
#include <time.h>
#include <inttypes.h>

#include "lsm.h"


static int64_t record_get_timestamp()
// this func is known to be inefficient, leave for now
{
    struct timespec ts;
    timespec_get(&ts, TIME_UTC);

    int64_t ms = (int64_t)ts.tv_sec * 1000LL + ts.tv_nsec / 1000000L;
	printf("Milliseconds: %ld \n", ms);
    return ms;
}


static Record *record_init(Tuple *t, uint8_t record_seq)
{
	if (t == nullptr) 
	{
		printf("nullptr for tuple\n");
		return nullptr;
	}

	Record *r = (Record*)malloc(sizeof(Record));

	r->record_seq = record_seq;
	r->record_ts = record_get_timestamp();
	r->tuple.key = t->key;
	r->tuple.val = t->val;
	return r;
}

static void record_destroy(Record *r)
{
	if (r == nullptr) return;
	free(r);
}

static Block *block_init() 
{
   Block* b = (Block*)malloc(sizeof(Block));
   b->block_id = 0;
   b->record_set_size = RECORD_SET_MAX;
   b->record_set = (Record **)malloc(RECORD_SET_MAX * sizeof(Record *));
   b->record_set_cap = 0;
   return b;
}

void block_destroy(Block *b)
{
	// free records, regardless of content, release memory
	// freeing the memory for the Records
	for (uint8_t i = 0; b->record_set_size < i; i++)
	{
		record_destroy(b->record_set[i]);
	}
	free(b->record_set); // freeing memory for array of Record ptrs

	free(b);
	return;
}

int block_add_record(Block *b, Record *r)
{
	if (b->record_set_cap + 1 >= RECORD_SET_MAX)
	{
		return -1;
	}
	
	b->record_set[b->record_set_cap] = r;
	b->record_set_cap++;

	return 0;
}

Block* block_create (Tuple *t_list, uint8_t t_size) 
{
	Block* block = block_init();

	int result = 0;
	for (int i = 0; i < t_size; i++) 
	{
		auto r = record_init(&t_list[i], i);
		if (r == nullptr) 
		{
			printf("record nullptr\n");
			return nullptr;
		};
		result = block_add_record(block, r);
		if (result < 0)
			perror("too many records in block\n");
	}

	return block;
}




