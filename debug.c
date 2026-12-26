#include <stdio.h>

#include "chunk.h"
#include "debug.h"
#include "value.h"

void disassembleLineEncoding(Chunk *chunk) {
    printf("== Line Encoding ==\n");
    printf("byte line times\n");
    for (int i = 0; i < chunk->lines_encoded.count; i++) {
        printf("%d ", chunk->lines_encoded.lines[i].code_first_idx);
        printf("%d ", chunk->lines_encoded.lines[i].line);
        printf("%d\n", chunk->lines_encoded.lines[i].times);
    }
}

void disassembleChunk(Chunk *chunk, const char *name) {
    printf("== %s ==\n", name);
    for (int offset = 0; offset < chunk->count;) {
        offset = disassembleInstruction(chunk, offset);
    }
}

static int constantInstruction(const char *name, Chunk *chunk, int offset) {
    uint8_t constant = chunk->code[offset + 1];
    printf("%-16s %4d '", name, constant);
    printValue(chunk->constants.values[constant]);
    printf("'\n");
    return offset + 2;
}

static int constantLongInstruction(const char *name, Chunk *chunk, int offset) {
    uint8_t upperEnd = chunk->code[offset + 1];
    uint8_t middleEnd = chunk->code[offset + 2];
    uint8_t lowerEnd = chunk->code[offset + 3];

    uint32_t constant = merge24bitInt(upperEnd, middleEnd, lowerEnd);

    Value value = chunk->constants.values[constant];

    printf("%-16s %4d %4d %4d '", name, upperEnd, middleEnd, lowerEnd);

    printValue(value);
    printf("'\n");
    return offset + 4;
}

static int simpleInstruction(const char *name, int offset) {
    printf("%s\n", name);
    return offset + 1;
}

int disassembleInstruction(Chunk *chunk, int offset) {
    printf("%04d ", offset);

    int line = getLine(chunk, offset);
    int line_lb = getLine(chunk, offset - 1);

    if (offset > 0 && line == line_lb) {
        printf("   | ");
    } else {
        printf("%4d ", line);
    }

    uint8_t instruction = chunk->code[offset];
    switch (instruction) {
    case OP_CONSTANT:
        return constantInstruction("OP_CONSTANT", chunk, offset);
    case OP_CONSTANT_LONG:
        return constantLongInstruction("OP_CONSTANT_LONG", chunk, offset);
    case OP_ADD:
        return simpleInstruction("OP_ADD", offset);
    case OP_SUBTRACT:
        return simpleInstruction("OP_SUBTRACT", offset);
    case OP_MULTIPLY:
        return simpleInstruction("OP_MULTIPLY", offset);
    case OP_DIVIDE:
        return simpleInstruction("OP_DIVIDE", offset);
    case OP_NEGATE:
        return simpleInstruction("OP_NEGATE", offset);
    case OP_RETURN:
        return simpleInstruction("OP_RETURN", offset);
    default:
        printf("Unknown opcode %d\n", instruction);
        return offset + 1;
    }
}
