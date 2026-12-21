#include <stdlib.h>
#include <notcurses/notcurses.h>

int main(void){
  struct notcurses_options opts = {
    .flags = NCOPTION_NO_ALTERNATE_SCREEN
              | NCOPTION_DRAIN_INPUT,
  };
  struct notcurses* nc = notcurses_core_init(&opts, NULL);
  if(!nc){
    return EXIT_FAILURE;
  }
  unsigned dimy, dimx;
  struct ncplane* n = notcurses_stddim_yx(nc, &dimy, &dimx);
  ncplane_printf_yx(n, dimy / 2 - 2, 0, "ࡢ\u200eࡣ\u200eࡤ\u200eࡥ\u200eࡦ\u200eࡧ\u200eࡨ\u200eࡩ\u200eࡪ\u200eࢠ\u200eࢡ\u200eࢢ\u200eࢣ\u200eࢤ\u200eࢥ\u200eࢦ\u200eࢧ\u200eࢨ\u200eࢩ\u200eࢪ\u200eࢫ\u200eࢬ\u200eࢭ\u200eࢮ\u200eࢯ\u200eࢰ\u200eࢱ\u200eࢲ\u200eࢳ\u200eࢴ\u200eࢶ\u200eࢷ\u200eࢸ\u200eࢹ\u200eࢺ\u200eࢻ\u200eࢼ\u200eࢽ\u200e࣢ः");
  ncplane_printf_yx(n, dimy / 2 - 1, 0, "࠲\u200e࠳\u200e࠴\u200e࠵\u200e࠶\u200e࠷\u200e࠸\u200e࠹\u200e࠺\u200e࠻\u200e࠼\u200e࠽\u200e࠾\u200eࡀ\u200eࡁ\u200eࡂ\u200eࡃ\u200eࡄ\u200eࡅ\u200eࡆ\u200eࡇ\u200eࡈ\u200eࡉ\u200eࡊ\u200eࡋ\u200eࡌ\u200eࡍ\u200eࡎ\u200eࡏ\u200eࡐ\u200eࡑ\u200eࡒ\u200eࡓ\u200eࡔ\u200eࡕ\u200eࡖ\u200eࡗ\u200eࡘ\u200e࡞\u200eࡡ");
  // no matter how the following string is displayed, the first hebrew
  // character is מ (mem), followed by י (yod), ל (lamed), etc.
  if(ncplane_printf_aligned(n, dimy / 2, NCALIGN_CENTER,
      "I can write English with מילים בעברית in the same sentence.") < 0){
    notcurses_stop(nc);
    return EXIT_FAILURE;
  }
  if(ncplane_printf_aligned(n, dimy / 2 + 1, NCALIGN_CENTER,
      "I can write English withמיליםבעבריתin the same sentence.") < 0){
    notcurses_stop(nc);
    return EXIT_FAILURE;
  }
  const char* brew = "םבעברஸீரோகிரிﻧﺎﻠﻘﺻﺮﻴﻧﻖﺻﺭﺎoshitﻠﺷﻮﻗﺎﻠﺴﻛﺮﻳﺓ";
  const char *b = brew;
  for(unsigned y = dimy / 2 + 2 ; y < dimy ; ++y){
    for(unsigned x = 0 ; x < dimx ; ++x){
      size_t bytes;
      if(ncplane_putegc_yx(n, y, x, b, &bytes) <= 0){
        break;
      }
      b += bytes;
      if(!*b){
        b = brew;
      }
    }
  }
  struct ncplane_options nopts = {
    .y = dimy / 2 + 3,
    .x = 8,
    .rows = dimy - (dimy / 2 + 5),
    .cols = dimx - 8 * 2,
  };
  struct ncplane* top = ncplane_create(n, &nopts);
  ncplane_set_base(top, " ", 0, 0);
  if(notcurses_render(nc)){
    notcurses_stop(nc);
    return EXIT_FAILURE;
  }
  notcurses_stop(nc);
  return EXIT_SUCCESS;
}
