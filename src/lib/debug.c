#include "internal.h"

ncloglevel_e loglevel = NCLOGLEVEL_SILENT;

void notcurses_debug(const notcurses* nc, FILE* debugfp){
  fbuf f;
  if(fbuf_init(&f, 0)){
    return;
  }
  notcurses_debug_fbuf(nc, &f);
  fbuf_finalize(&f, debugfp);
}
