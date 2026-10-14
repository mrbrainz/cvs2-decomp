#include "common.h"

INCLUDE_ASM("asm/nonmatchings/api", goku_connect);

INCLUDE_ASM("asm/nonmatchings/api", setu_end);

INCLUDE_ASM("asm/nonmatchings/api", dic_open);

INCLUDE_ASM("asm/nonmatchings/api", dic_close);

INCLUDE_ASM("asm/nonmatchings/api", dic_snssyn);

INCLUDE_ASM("asm/nonmatchings/api", main_snssyn);

INCLUDE_ASM("asm/nonmatchings/api", set_synref);

INCLUDE_ASM("asm/nonmatchings/api", exist_synref);

INCLUDE_ASM("asm/nonmatchings/api", next_wd);

INCLUDE_ASM("asm/nonmatchings/api", dic_getsyn);

INCLUDE_ASM("asm/nonmatchings/api", main_getsyn);

INCLUDE_ASM("asm/nonmatchings/api", dic_get1wd);

INCLUDE_ASM("asm/nonmatchings/api", get1wd);

INCLUDE_ASM("asm/nonmatchings/api", set_wds);

INCLUDE_ASM("asm/nonmatchings/api", dic_getallwd);

INCLUDE_ASM("asm/nonmatchings/api", getallwd);

INCLUDE_ASM("asm/nonmatchings/api", ins_wds);

INCLUDE_ASM("asm/nonmatchings/api", dic_learn);

INCLUDE_ASM("asm/nonmatchings/api", clear_rtime);

INCLUDE_ASM("asm/nonmatchings/api", clear_allrtime);

INCLUDE_ASM("asm/nonmatchings/api", max_rtime);

INCLUDE_ASM("asm/nonmatchings/api", dic_touroku);

INCLUDE_ASM("asm/nonmatchings/api", end_page);

INCLUDE_ASM("asm/nonmatchings/api", shiftpage);

INCLUDE_ASM("asm/nonmatchings/api", dic_delete);

INCLUDE_ASM("asm/nonmatchings/api", delwd);

INCLUDE_ASM("asm/nonmatchings/api", dic_tmptouroku);

INCLUDE_ASM("asm/nonmatchings/api", dic_newlearn);

INCLUDE_ASM("asm/nonmatchings/api", isnum);

INCLUDE_ASM("asm/nonmatchings/api", dic_freeentid);

INCLUDE_ASM("asm/nonmatchings/api", dic_getgaku);

INCLUDE_ASM("asm/nonmatchings/api", dic_get1num);

INCLUDE_ASM("asm/nonmatchings/api", set_num);

INCLUDE_ASM("asm/nonmatchings/api", dic_getallnum);

INCLUDE_ASM("asm/nonmatchings/api", ask_strncmp);

INCLUDE_ASM("asm/nonmatchings/api", d_open);

INCLUDE_ASM("asm/nonmatchings/api", d_read);

INCLUDE_ASM("asm/nonmatchings/api", d_write);

INCLUDE_ASM("asm/nonmatchings/api", d_close);

INCLUDE_ASM("asm/nonmatchings/api", d_seek);

INCLUDE_ASM("asm/nonmatchings/api", set_dicname);

INCLUDE_ASM("asm/nonmatchings/api", open_dic);

INCLUDE_ASM("asm/nonmatchings/api", close_dic);

INCLUDE_ASM("asm/nonmatchings/api", seek_dic);

INCLUDE_ASM("asm/nonmatchings/api", init_page);

INCLUDE_ASM("asm/nonmatchings/api", read_head);

INCLUDE_ASM("asm/nonmatchings/api", flush_head);

INCLUDE_ASM("asm/nonmatchings/api", read_index);

INCLUDE_ASM("asm/nonmatchings/api", chk_entry2);

INCLUDE_ASM("asm/nonmatchings/api", set_entry2);

INCLUDE_ASM("asm/nonmatchings/api", srch_page);

INCLUDE_ASM("asm/nonmatchings/api", page_fix);

INCLUDE_ASM("asm/nonmatchings/api", calc_pulen);

INCLUDE_ASM("asm/nonmatchings/api", prefix);

INCLUDE_ASM("asm/nonmatchings/api", init_page_tab);

INCLUDE_ASM("asm/nonmatchings/api", write_page);

INCLUDE_ASM("asm/nonmatchings/api", read_page);

INCLUDE_ASM("asm/nonmatchings/api", load_page);

INCLUDE_ASM("asm/nonmatchings/api", update_nowpage);

INCLUDE_ASM("asm/nonmatchings/api", flush_pages);

INCLUDE_ASM("asm/nonmatchings/api", init_entid_tab);

INCLUDE_ASM("asm/nonmatchings/api", set_entid_tab);

INCLUDE_ASM("asm/nonmatchings/api", get_entid_tab);

INCLUDE_ASM("asm/nonmatchings/api", get_maxtime);

INCLUDE_ASM("asm/nonmatchings/api", update_entid_rtime);

INCLUDE_ASM("asm/nonmatchings/api", free_entid_tab);

INCLUDE_ASM("asm/nonmatchings/api", clear_entid_tmpall);

INCLUDE_ASM("asm/nonmatchings/api", clear_entid_tmp);

INCLUDE_ASM("asm/nonmatchings/api", init_temp);

INCLUDE_ASM("asm/nonmatchings/api", flush_temp);

INCLUDE_ASM("asm/nonmatchings/api", init_node_tab);

INCLUDE_ASM("asm/nonmatchings/api", init_hash_tab);

INCLUDE_ASM("asm/nonmatchings/api", reset_temp);

INCLUDE_ASM("asm/nonmatchings/api", hashfunc);

INCLUDE_ASM("asm/nonmatchings/api", alloc_node);

INCLUDE_ASM("asm/nonmatchings/api", free_node);

INCLUDE_ASM("asm/nonmatchings/api", alloc_record);

INCLUDE_ASM("asm/nonmatchings/api", srch_node);

INCLUDE_ASM("asm/nonmatchings/api", page_gc);

INCLUDE_ASM("asm/nonmatchings/api", tmpoffset);

INCLUDE_ASM("asm/nonmatchings/api", load_temp);

INCLUDE_ASM("asm/nonmatchings/api", read_temp);

INCLUDE_ASM("asm/nonmatchings/api", write_temp);

INCLUDE_ASM("asm/nonmatchings/api", newwdlen);

INCLUDE_ASM("asm/nonmatchings/api", updwdlen);

INCLUDE_ASM("asm/nonmatchings/api", set_record);

INCLUDE_ASM("asm/nonmatchings/api", upd_record);

INCLUDE_ASM("asm/nonmatchings/api", tmp_touroku);

INCLUDE_ASM("asm/nonmatchings/api", tmp_snssyn);

INCLUDE_ASM("asm/nonmatchings/api", tmp_getsyn);

INCLUDE_ASM("asm/nonmatchings/api", shift_temp);

INCLUDE_ASM("asm/nonmatchings/api", update_nowtmp);

INCLUDE_ASM("asm/nonmatchings/api", setkbuflen);

INCLUDE_ASM("asm/nonmatchings/api", setkbuf);

INCLUDE_ASM("asm/nonmatchings/api", getkbuflen);

INCLUDE_ASM("asm/nonmatchings/api", getkbuf);

INCLUDE_ASM("asm/nonmatchings/api", iskanji);

INCLUDE_ASM("asm/nonmatchings/api", api_funcent);

INCLUDE_ASM("asm/nonmatchings/api", api_Rstrconv);

INCLUDE_ASM("asm/nonmatchings/api", api_henkan);

INCLUDE_ASM("asm/nonmatchings/api", get_kouhostr);

INCLUDE_ASM("asm/nonmatchings/api", api_movekh);

INCLUDE_ASM("asm/nonmatchings/api", api_moveblk);

INCLUDE_ASM("asm/nonmatchings/api", api_allfix);

INCLUDE_ASM("asm/nonmatchings/api", api_select);

INCLUDE_ASM("asm/nonmatchings/api", api_dicopen);

INCLUDE_ASM("asm/nonmatchings/api", api_dicclose);

INCLUDE_ASM("asm/nonmatchings/api", api_touroku);

INCLUDE_ASM("asm/nonmatchings/api", syn_2to3);

INCLUDE_ASM("asm/nonmatchings/api", apis_dicname);

INCLUDE_ASM("asm/nonmatchings/api", api_khlong);

INCLUDE_ASM("asm/nonmatchings/api", api_khshort);

INCLUDE_ASM("asm/nonmatchings/api", api_backbunsetu);

INCLUDE_ASM("asm/nonmatchings/api", api_nextbunsetu);

INCLUDE_ASM("asm/nonmatchings/api", api_khhenkan);

INCLUDE_ASM("asm/nonmatchings/api", api_none);

INCLUDE_ASM("asm/nonmatchings/api", first_kouho);

INCLUDE_ASM("asm/nonmatchings/api", init_kouho);

INCLUDE_ASM("asm/nonmatchings/api", all_kouho);

INCLUDE_ASM("asm/nonmatchings/api", get_kouholist);
