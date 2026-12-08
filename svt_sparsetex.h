typedef struct svt_sparseupdater_st svt_sparseupdater;
extern svt_sparseupdater *svt_sparse_new(int w, int h);
extern void svt_sparse_add(svt_sparseupdater *p, int x, int y);
extern void svt_sparse_process_blocks(svt_sparseupdater *, void (*func)(int,int,int,int,void *data), void *data);