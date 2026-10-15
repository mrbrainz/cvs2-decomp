typedef struct sceDmaChan sceDmaChan;
extern sceDmaChan *dch[];
sceDmaChan *sceDmaGetChan(unsigned int id) { return (id < 10) ? dch[id] : 0; }
