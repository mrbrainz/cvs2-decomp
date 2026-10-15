/* `make sndtest`: plays AFS00 BGM n (default 0) via sdStreamStartN for SECS seconds (default 5).
   PORT_HEADLESS=1: renders 1 s offline and checks it is not silent. */
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include "port_snd.h"
int sdStreamStartN(int n); int sdStreamStopN(void);
int main(int argc, char **argv) {
    int n = argc > 1 ? atoi(argv[1]) : 0, secs = argc > 2 ? atoi(argv[2]) : 5, i; long peak = 0;
    const char *h = getenv("PORT_HEADLESS");
    sdStreamStartN(n);
    if (h && *h == '1') {
        static int16_t buf[PORT_SND_RATE * 2];
        port_snd_render(buf, PORT_SND_RATE);
        for (i = 0; i < PORT_SND_RATE * 2; i++) if (abs(buf[i]) > peak) peak = abs(buf[i]);
        printf("sndtest: BGM %d peak %ld\n", n, peak);
        return peak > 0 ? 0 : 1;
    }
    printf("sndtest: playing BGM %d for %d s\n", n, secs);
    sleep(secs); sdStreamStopN();
    return 0;
}
