#include <stdio.h>
#include <stdlib.h>

#include "chunk.h"
#include "lines_encoded.h"
#include "memory.h"

void initChunk(Chunk *chunk) {
    chunk->count = 0;
    chunk->capacity = 0;
    chunk->code = NULL;
    initValueArray(&chunk->constants);
    initLinesEncoded(&chunk->lines_encoded);
}

void freeChunk(Chunk *chunk) {
    FREE_ARRAY(uint8_t, chunk->code, chunk->capacity);
    freeValueArray(&chunk->constants);
    freeLinesEncoded(&chunk->lines_encoded);
    initChunk(chunk);
}

void writeChunk(Chunk *chunk, uint8_t byte, int line) {
    if (chunk->capacity < chunk->count + 1) {
        int old_capacity = chunk->capacity;
        chunk->capacity = GROW_CAPACITY(old_capacity);
        chunk->code =
            GROW_ARRAY(uint8_t, chunk->code, old_capacity, chunk->capacity);
    }

    chunk->code[chunk->count] = byte;
    writeLineToEnconding(&chunk->lines_encoded, line, byte);
    chunk->count++;
}

void writeConstant(Chunk *chunk, Value value, int line) {
    int constant = addConstant(chunk, value);
    if (constant < 256) {
        writeChunk(chunk, OP_CONSTANT, line);
        writeChunk(chunk, constant, line);
        return;
    }

    Num24bit operand = split24bitInt(constant);
    writeChunk(chunk, OP_CONSTANT_LONG, line);
    writeChunk(chunk, operand.upperEnd, line);
    writeChunk(chunk, operand.middleEnd, line);
    writeChunk(chunk, operand.lowerEnd, line);
}

uint32_t merge24bitInt(uint8_t upper, uint8_t middle, uint8_t lower) {
    return (upper << 8) | (middle << 4) | lower;
}

Num24bit split24bitInt(int value) {
    Num24bit result;
    result.upperEnd = value >> 8;
    result.middleEnd = (0b11110000 & value) >> 4;
    result.lowerEnd = 0b1111 & value;
    return result;
}

int addConstant(Chunk *chunk, Value value) {
    writeValueArray(&chunk->constants, value);
    return chunk->constants.count - 1;
}

int getLine(Chunk *chunk, int offset) {
    int line_count = 0;
    for (int i = 0; i < chunk->count; i++) {
        for (int j = 0; j < chunk->lines_encoded.lines[i].times; j++) {
            if (line_count == offset) {
                return chunk->lines_encoded.lines[i].line;
            }
            line_count += 1;
        }
    }
    return -1;
}
