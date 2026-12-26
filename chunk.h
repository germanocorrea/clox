#ifndef clox_chunk_h
#define clox_chunk_h

#include "common.h"
#include "lines_encoded.h"
#include "value.h"

typedef enum {
    OP_CONSTANT,
    OP_CONSTANT_LONG,
    OP_ADD,
    OP_SUBTRACT,
    OP_MULTIPLY,
    OP_DIVIDE,
    OP_NEGATE,
    OP_RETURN,
} OpCode;

typedef struct {
    int count;
    int capacity;
    uint8_t *code;
    LinesEncoded lines_encoded;
    ValueArray constants;
} Chunk;

typedef struct {
    int upperEnd;
    int middleEnd;
    int lowerEnd;
} Num24bit;

void initChunk(Chunk *chunk);
void freeChunk(Chunk *chunk);
void writeChunk(Chunk *chunk, uint8_t byte, int line);
int addConstant(Chunk *chunk, Value value);
int getLine(Chunk *chunk, int idx);
void writeConstant(Chunk *chunk, Value value, int line);
Num24bit split24bitInt(int value);
uint32_t merge24bitInt(uint8_t upper, uint8_t middle, uint8_t lower);

#endif
