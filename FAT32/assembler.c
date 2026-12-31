#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <stdlib.h>

typedef struct {
    uint64_t low64;   // lower 64 bits
    uint8_t  high1;   // the 65th bit
} instr65;

instr65 make_instr(uint8_t opcode, uint16_t in, uint16_t out, uint32_t extra, uint8_t high) {
    instr65 x;
    x.low64 = 0;
    x.low64 |= ((uint64_t)opcode) << 56;
    x.low64 |= ((uint64_t)in)     << 40;
    x.low64 |= ((uint64_t)out)    << 24;
    x.low64 |= ((uint64_t)extra);
    x.high1 = high & 1;
    return x;
}

void write_instr(FILE *f, instr65 x) {
    fwrite(&x.low64, sizeof(uint64_t), 1, f);
    fwrite(&x.high1, sizeof(uint8_t), 1, f);
}

uint16_t reg(const char *s) {
    // convert register name to number (A→1, B→2, etc.)
    return (uint16_t)(toupper(s[0]) - 'A' + 1);
}

int main(int argc, char **argv) {
    if (argc < 3) {
        printf("usage: asm65 input.asm output.bin\n");
        return 1;
    }

    FILE *in = fopen(argv[1], "r");
    FILE *out = fopen(argv[2], "wb");
    char line[256];

    while (fgets(line, sizeof(line), in)) {
        char op[32];
        if (sscanf(line, "%31s", op) != 1) continue;

        if (!strcmp(op, "MOV")) {
            char a[16], b[16];
            sscanf(line, "MOV %15s %15s", a, b);
            write_instr(out, make_instr(0x01, reg(a), reg(b), 0, 0));
        }

        else if (!strcmp(op, "ADD")) {
            char a[16], b[16];
            sscanf(line, "ADD [%15[^]]] [%15[^]]]", a, b);
            write_instr(out, make_instr(0x02, reg(a), reg(b), 0, 0));
        }

        else if (!strcmp(op, "MSG")) {
            char *p = strchr(line, '"');
            char *q = strrchr(line, '"');
            if (p && q && q > p) {
                char msg[128];
                strncpy(msg, p+1, q-p-1);
                msg[q-p-1] = 0;
                uint32_t ptr = (uint32_t)ftell(out); // simplistic pointer
                write_instr(out, make_instr(0x03, 0, 0, ptr, 0));
                fwrite(msg, strlen(msg)+1, 1, out);
            }
        }

        else if (strstr(line, ")D(")) {
            char a[16], b[16];
            sscanf(line, "(%15[^)])D(%15[^)])", a, b);
            write_instr(out, make_instr(0x04, reg(a), reg(b), 0, 0));
        }

        else if (!strcmp(op, "JMP")) {
            char label[32];
            sscanf(line, "JMP %31s", label);
            uint32_t target = 0; // label resolution omitted
            write_instr(out, make_instr(0x05, 0, 0, target, 0));
        }

        else if (!strcmp(op, "NEG")) {
            char a[16], b[16];
            sscanf(line, "NEG [%15[^]]]-[%15[^]]]", a, b);
            write_instr(out, make_instr(0x06, reg(a), reg(b), 0, 0));
        }
    }

    fclose(in);
    fclose(out);
    return 0;
}
