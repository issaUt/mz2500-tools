#include "mzd88.h"
#include <assert.h>
#include <setjmp.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static jmp_buf failure;
static int expecting_error;

void mzd88_error(const char *message) {
    if (expecting_error) longjmp(failure, 1);
    fprintf(stderr, "%s\n", message);
    exit(1);
}

int main(void) {
    const struct tm clock = {.tm_year=126, .tm_mon=11, .tm_mday=13, .tm_hour=15, .tm_min=30};
    const uint8_t program[] = {0x3e, 0x01, 0xc9};
    uint8_t text[255], rec[256], raw[32], used[MZD88_DATA];
    char name[18];
    uint8_t *disk = mzd88_blank(&clock);
    assert(disk[27] == 0x10 && mzd88_sector_offset(0, 1) == 688);
    mzd88_add("PROG", program, sizeof program, 1, 0x8000, 0x8000, raw);
    assert(mzd88_root_entry(1, name, raw) && strcmp(name, "PROG") == 0);
    assert(raw[0] == 1 && raw[20] == 3 && raw[23] == 0x80 && raw[25] == 0x80);
    assert(raw[26] == 0x26 && raw[27] == 0x92 && raw[28] == 0x6a && raw[29] == 0xb0);
    mzd88_read(raw[30] + 256 * raw[31], rec);
    assert(memcmp(rec, program, sizeof program) == 0);
    mzd88_mkdir("dir");
    memset(text, 'a', sizeof text);
    mzd88_add("dir/TXT", text, sizeof text, 3, 0, 0, raw);
    int start = raw[30] + 256 * raw[31];
    mzd88_read(start, rec);
    assert(!memcmp(rec, text, 254) && rec[254] + 256 * rec[255] == start + 1);
    mzd88_read(start + 1, rec);
    assert(rec[0] == 'a' && !rec[254] && !rec[255]);
    mzd88_bitmap(used);
    assert(used[0] && used[5] && !used[6]);
    expecting_error = 1;
    if (setjmp(failure) == 0) {
        mzd88_add("PROG", program, sizeof program, 1, 0, 0, NULL);
        return 1;
    }
    expecting_error = 0;
    mzd88_close();
    mzd88_blank(&clock);
    assert(!mzd88_root_entry(1, name, raw));
    mzd88_close();
    puts("PASS mzd88 library");
    return 0;
}
