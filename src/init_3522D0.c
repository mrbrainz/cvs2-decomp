#include "common.h"
#include "plw.h"
typedef long long s64;
typedef unsigned long long u64;
typedef s32 M2C_UNK;
typedef s8  M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
M2C_UNK strcpy(M2C_UNK *, s32);
extern u8 mydicname[];
void set_dicname();
s32 FAskRom_Write();
void d_write();
s32 FAskRom_Seek();
void d_seek();
s32 FAskRom_Read();
void d_read();
s32 FAskRom_Open();
void d_open();
s32 FAskRom_Close();
void d_close();

INCLUDE_ASM("asm/nonmatchings/init_3522D0", dic_getallnum);

INCLUDE_ASM("asm/nonmatchings/init_3522D0", ask_strncmp);

void d_open(void) {
    FAskRom_Open();
}

void d_read(void) {
    FAskRom_Read();
}

void d_write(void) {
    FAskRom_Write();
}

void d_close(void) {
    FAskRom_Close();
}

void d_seek(void) {
    FAskRom_Seek();
}

void set_dicname(s32 arg0) {
    strcpy((void *)mydicname, arg0);
}

INCLUDE_ASM("asm/nonmatchings/init_3522D0", open_dic);

INCLUDE_ASM("asm/nonmatchings/init_3522D0", close_dic);

INCLUDE_ASM("asm/nonmatchings/init_3522D0", seek_dic);

INCLUDE_ASM("asm/nonmatchings/init_3522D0", init_page);

INCLUDE_ASM("asm/nonmatchings/init_3522D0", read_head);

INCLUDE_ASM("asm/nonmatchings/init_3522D0", flush_head);

INCLUDE_ASM("asm/nonmatchings/init_3522D0", read_index);

INCLUDE_ASM("asm/nonmatchings/init_3522D0", chk_entry2);

INCLUDE_ASM("asm/nonmatchings/init_3522D0", set_entry2);

INCLUDE_ASM("asm/nonmatchings/init_3522D0", srch_page);

INCLUDE_ASM("asm/nonmatchings/init_3522D0", page_fix);

INCLUDE_ASM("asm/nonmatchings/init_3522D0", calc_pulen);

INCLUDE_ASM("asm/nonmatchings/init_3522D0", prefix);

INCLUDE_ASM("asm/nonmatchings/init_3522D0", init_page_tab);

INCLUDE_ASM("asm/nonmatchings/init_3522D0", write_page);

INCLUDE_ASM("asm/nonmatchings/init_3522D0", read_page);

INCLUDE_ASM("asm/nonmatchings/init_3522D0", load_page);

INCLUDE_ASM("asm/nonmatchings/init_3522D0", update_nowpage);

INCLUDE_ASM("asm/nonmatchings/init_3522D0", flush_pages);

INCLUDE_ASM("asm/nonmatchings/init_3522D0", init_entid_tab);

INCLUDE_ASM("asm/nonmatchings/init_3522D0", set_entid_tab);

INCLUDE_ASM("asm/nonmatchings/init_3522D0", get_entid_tab);

INCLUDE_ASM("asm/nonmatchings/init_3522D0", get_maxtime);

INCLUDE_ASM("asm/nonmatchings/init_3522D0", update_entid_rtime);

INCLUDE_ASM("asm/nonmatchings/init_3522D0", free_entid_tab);

INCLUDE_ASM("asm/nonmatchings/init_3522D0", clear_entid_tmpall);

INCLUDE_ASM("asm/nonmatchings/init_3522D0", clear_entid_tmp);

INCLUDE_ASM("asm/nonmatchings/init_3522D0", init_temp);

INCLUDE_ASM("asm/nonmatchings/init_3522D0", flush_temp);

INCLUDE_ASM("asm/nonmatchings/init_3522D0", init_node_tab);

INCLUDE_ASM("asm/nonmatchings/init_3522D0", init_hash_tab);

INCLUDE_ASM("asm/nonmatchings/init_3522D0", reset_temp);

INCLUDE_ASM("asm/nonmatchings/init_3522D0", hashfunc);

INCLUDE_ASM("asm/nonmatchings/init_3522D0", alloc_node);

INCLUDE_ASM("asm/nonmatchings/init_3522D0", free_node);

INCLUDE_ASM("asm/nonmatchings/init_3522D0", alloc_record);

INCLUDE_ASM("asm/nonmatchings/init_3522D0", srch_node);

INCLUDE_ASM("asm/nonmatchings/init_3522D0", page_gc);

INCLUDE_ASM("asm/nonmatchings/init_3522D0", tmpoffset);

INCLUDE_ASM("asm/nonmatchings/init_3522D0", load_temp);

INCLUDE_ASM("asm/nonmatchings/init_3522D0", read_temp);

INCLUDE_ASM("asm/nonmatchings/init_3522D0", write_temp);

INCLUDE_ASM("asm/nonmatchings/init_3522D0", newwdlen);

INCLUDE_ASM("asm/nonmatchings/init_3522D0", updwdlen);

INCLUDE_ASM("asm/nonmatchings/init_3522D0", set_record);
