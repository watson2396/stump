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
	uint64_t record_id;
} Record;

// block contains records
typedef struct 
{
	uint64_t block_id;
	uint8_t record_set_size;
	Record *record_set[]; // dynamic so keep last
} Block;

int block_add_record(Block *b, Record *r);
Block* block_create (Tuple* t_list, uint8_t t_size);
