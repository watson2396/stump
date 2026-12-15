// <-(o-o)->
#include <stdint.h>
#include <stdlib.h>
#include <stdio.h>

#include "lsm.h"


static Record *record_init(Tuple *t)
{
	Record *r = (Record*)malloc(sizeof(Record));

	r->record_id = 0;
	r->tuple.key = t->key; 
	r->tuple.val = t->val;
	return r;
}

static Block *block_init() 
{
   Block* b = (Block*)malloc(sizeof(Block));
   b->block_id = 0;
   b->record_set_size = 0;
   return b;
}

int block_add_record(Block *b, Record *r)
{
	if (b->record_set_size + 1 < RECORD_SET_MAX)
	{
		b->record_set[b->record_set_size] = r;
		b->record_set_size++;

		return 0;
	}
	
	return -1;
}

Block* block_create (Tuple* t_list, uint8_t t_size) 
{
	// loop over list and create Record from tuple
	// add Record to block
	// return
	
	Block* block = block_init();

	int result = 0;
	for (int i = 0; i < t_size; i++) 
	{
		auto r = record_init(&t_list[i]);
		result = block_add_record(block, r);
		if (result < 0)
			perror("too many records in block");
	}

	return block;
}

// manifest - tracks blocks



