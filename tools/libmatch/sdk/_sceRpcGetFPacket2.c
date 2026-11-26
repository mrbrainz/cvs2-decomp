/* request/_sceRpcGetFPacket2 — ee-gcc2.9-991111 -O2 -G0 */
typedef struct {
    char pad[0x1C];
    char *pkt_addr;
    int pkt_max;
} sceSifRpcSystemData;

void *_sceRpcGetFPacket(sceSifRpcSystemData *bd);

void *_sceRpcGetFPacket2(sceSifRpcSystemData *bd, int rid) {
    if (rid < 0 || rid >= bd->pkt_max) {
        return _sceRpcGetFPacket(bd);
    } else {
        return bd->pkt_addr + (rid * 64);
    }
}
