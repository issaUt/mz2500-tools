/* CLIと同じ処理でメモリ上のディスクを操作する。 */
static Disk image;
_Static_assert(MZD88_SIZE == DISK_SIZE && MZD88_DATA == DATA_BLOCKS, "D88 geometry");

void mzd88_close(void) {
    free(image.bytes);
    image.bytes = NULL;
}

uint8_t *mzd88_blank(const struct tm *timestamp) {
    mzd88_close();
    if (!timestamp) die("missing timestamp");
    image_clock = *timestamp;
    blank_disk(&image, "");
    return image.bytes;
}

static Disk *current_image(void) {
    if (!image.bytes) die("no image");
    return &image;
}

size_t mzd88_sector_offset(int track, int sector) {
    if (track < 0 || track >= TRACKS || sector < 1 || sector > SECTORS_PER_TRACK)
        die("invalid track or sector");
    return sector_header_offset(track, sector);
}

void mzd88_read(int record, uint8_t out[256]) {
    read_record(current_image(), record, out);
}

void mzd88_write(int record, const uint8_t data[256]) {
    write_record(current_image(), record, data);
}

void mzd88_bitmap(uint8_t used[MZD88_DATA]) {
    read_bitmap(current_image(), used);
}

void mzd88_set_bitmap(const uint8_t used[MZD88_DATA]) {
    write_bitmap(current_image(), used);
}

void mzd88_mkdir(const char *path) {
    make_directory(current_image(), path);
}

void mzd88_add(const char *path, const uint8_t *data, size_t length,
               uint8_t mode, uint16_t load, uint16_t exec, uint8_t *raw) {
    char leaf[18];
    if (!data || length > UINT16_MAX || mode < MODE_OBJ || mode > MODE_BRD)
        die("invalid file");
    resolve_parent(current_image(), path, leaf);
    DirectoryEntry e = add_bytes(&image, data, length, leaf, mode, load, exec);
    if (raw) entry_to_raw(&e, raw);
}

int mzd88_root_entry(int index, char name[18], uint8_t raw[32]) {
    if (index < 0 || index >= DIRECTORY_ENTRIES) die("invalid index");
    DirectoryEntry e;
    current_image()->directory_base = DIRECTORY_START_RECORD;
    read_directory_entry(&image, index, &e);
    copy_cstr(name, 18, e.name);
    entry_to_raw(&e, raw);
    return entry_used(&e);
}

/* 管理表を再構築するときに使用。割当ビットは呼出側が更新する。 */
void mzd88_clear_root_entry(int index) {
    if (index < 0 || index >= DIRECTORY_ENTRIES) die("invalid index");
    DirectoryEntry e;
    current_image()->directory_base = DIRECTORY_START_RECORD;
    empty_entry(index, &e);
    write_directory_entry(&image, index, &e);
}
