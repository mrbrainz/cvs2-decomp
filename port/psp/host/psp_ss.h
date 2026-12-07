#ifndef PSP_SS_H
#define PSP_SS_H
/* psp_ss.c: sprite sets (flTransSS) drawn from their tile cache textures */
int      psp_trans_ss(int n, int frame, const float m[4][4], unsigned argb, int palbase);
void     psp_ss_frame(void);                                              /* a new frame starts */
unsigned psp_ss_colour(unsigned r, unsigned g, unsigned b, unsigned a);   /* GS 0..0x80 to a GE vertex colour */
#endif
