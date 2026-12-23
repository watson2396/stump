// <-(o-o)->
#include <stdint.h>

// how do blocks point to each other?
// is there a difference between the memtable and durable tables (durtables)?

constexpr uint8_t RECORD_SET_MAX = 255;

typedef struct
{
	uint16_t key;
	uint16_t val;
} Tuple;

// ? should this row focused or column focused? 
typedef struct 
{
	Tuple tuple;
	bool record_alive;
	uint64_t record_seq;
	int64_t record_ts;
} Record;

typedef struct 
// building block (heh) of lsm-tree
{
	uint64_t block_id;

	uint8_t record_set_size;
	uint8_t record_set_cap;



	Record **record_set; // dynamic so keep last
} Block;

typedef struct
// Metadata for lsm-tree and blocks that make it up
{


} Manifest;

typedef struct
{
	Manifest *manifest;
	Block *root_block;
} LsmTree;

int block_add_record(Block *b, Record *r);
Block* block_create (Tuple* t_list, uint8_t t_size);
void block_destroy(Block *b);


