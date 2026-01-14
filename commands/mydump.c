#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>

#include "mydump.h"

void mydump(const char *pid, const char *start_addr, const char *end_addr, const char *output_file) {
    if (!pid || !start_addr || !end_addr || !output_file) {
        fprintf(stderr, "Usage: mydump -p <PID> --start 0x... --end 0x... -o <fichier>\n");
        return;
    }

    unsigned long start = strtoul(start_addr, NULL, 16);
    unsigned long end = strtoul(end_addr, NULL, 16);

    if (start >= end) {
        fprintf(stderr, "mydump: start >= end\n");
        return;
    }

    char mem_path[256];
    snprintf(mem_path, sizeof(mem_path), "/proc/%s/mem", pid);

    FILE *mem = fopen(mem_path, "rb");
    if (!mem) {
        perror("mydump");
        return;
    }

    FILE *out = fopen(output_file, "wb");
    if (!out) {
        perror("mydump");
        fclose(mem);
        return;
    }

    if (fseek(mem, (long)start, SEEK_SET) != 0) {
        perror("mydump: seek");
        fclose(mem);
        fclose(out);
        return;
    }

    size_t size = end - start;
    char buf[4096];
    size_t total = 0;

    while (total < size) {
        size_t to_read = (size - total < sizeof(buf)) ? (size - total) : sizeof(buf);
        size_t n = fread(buf, 1, to_read, mem);
        if (n == 0) break;
        fwrite(buf, 1, n, out);
        total += n;
    }

    fclose(mem);
    fclose(out);

    printf("mydump: %zu bytes -> %s\n", total, output_file);
}

