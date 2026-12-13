#ifndef MZD88_H
#define MZD88_H
#include <stdint.h>
#include <stddef.h>
#include <time.h>

/* 標準2DD用。-DMZD88_LIBRARY で mzd88.c をコンパイルしてリンクする。
 * 失敗時は呼出側で定義した mzd88_error に制御を渡す。復帰しないこと。
 * 一度に1枚を生成する。返却画像は次の初期化または解放まで有効。 */
void mzd88_error(const char *message);
enum { MZD88_SIZE=697008, MZD88_BLOCKS=1280, MZD88_FIRST=24,
       MZD88_DATA=MZD88_BLOCKS-MZD88_FIRST };
uint8_t *mzd88_blank(const struct tm *timestamp);
void mzd88_close(void);
size_t mzd88_sector_offset(int track, int sector);
void mzd88_read(int record, uint8_t out[256]);
void mzd88_write(int record, const uint8_t data[256]);
void mzd88_bitmap(uint8_t used[MZD88_DATA]);
void mzd88_set_bitmap(const uint8_t used[MZD88_DATA]);
int mzd88_root_entry(int index, char name[18], uint8_t raw[32]);
void mzd88_clear_root_entry(int index);
void mzd88_mkdir(const char *path);
/* ディスク上の32バイトの登録情報を必要に応じて raw に返す。 */
void mzd88_add(const char *path, const uint8_t *data, size_t length,
               uint8_t mode, uint16_t load, uint16_t exec, uint8_t *raw);
#endif
