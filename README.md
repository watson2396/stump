# stump
It's not a log it's a stump

I'm stumped.

- [Milestones](#milestones)
- [References](#references)
- [Components](#components)

## Milestones


### Basic data structures  
Just capture values, then print them out. Create basic functions for actions and call them directly for now. 
No need for any parsing of commands this early.

[ ] k/v int values
[ ] memtable

### Sort k/v in memory

[ ] sort the k/v pairs in the memtable

## References


LSM-trees
- https://www.cs.umb.edu/~poneil/lsmtree.pdf  
- https://dsf.berkeley.edu/cs286/papers/lsm-acta1996.pdf

LevelDB (C++): read doc/table_format.md first, then table/block_builder.cc, table/table_builder.cc and table/table.cc.
- https://github.com/google/leveldb/blob/main/doc/table_format.md

RocksDB (C++): the BlockBasedTable format page lays out the file as data blocks, meta blocks, an index block and a fixed-size footer. The code is in table/block_based/. github
- https://github.com/meta/rocksdb/wiki/Rocksdb-BlockBasedTable-Format

Pebble (Go): a LevelDB/RocksDB inspired key-value store used by CockroachDB. See the sstable/ directory. github

Memtables & SStables
- https://static.googleusercontent.com/media/research.google.com/en//archive/bigtable-osdi06.pdf

## Components

SSTables (Blocks)
- Block level
- Block key range
- Block memtable

Manifest
- maintains metadata of blocks

SSTable log (Log)


**Level-tiered approach**

- all blocks are the same size
- each level is a collection of blocks with *non-overlapping* key ranges
- to compact, pick blocks from L(i) and merge with blocks in L(i+1)



