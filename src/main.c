#include "../inc/sdl_handle.h"
#include "../inc/sdl_plot.h"
#include "/home/luigi/CSerialPort/bindings/c/cserialport.h"
#include "math.h"
#include <SDL2/SDL.h>
#include <stdlib.h>

#define POINTS 600

int main() {
  initSDL(720, 480);
  SDL_Plot *plot;

  plot = SDL_Plot_Init(POINTS, (SDL_Rect){0, 0, 720, 480});

  for (int i = 0; i < POINTS; i++) {
    plot->dataX[i] = (float)i * 0.1;
    // plot->dataX[i] = 1023 * (float)rand() / (float)RAND_MAX;
    plot->dataY[i] = 1 + sinf(plot->dataX[i] * 2 * 3.14 * 1E2);
  }

  //  plot->scaleX = 10;
  //  plot->scaleY
  SDL_Plot_Autoscale(plot);
  printf("Scale X: %.2f ScaleY :%2.f\n", plot->scaleX, plot->scaleY);
  SDL_Plot_RefreshData(plot);

  while (!checkQuitEvent()) {
    SDL_Plot_RenderData(plot, getRendSDL());
  }

  SDL_Plot_Destroy(plot);
  quitSDL();
  return 0;
}
