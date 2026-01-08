#include "../inc/sdl_plot.h"
#include <SDL2/SDL_render.h>

SDL_Plot *SDL_Plot_Init(uint32_t pointCount, SDL_Rect plotDims) {
  SDL_Plot *plot = NULL;

  plot = malloc(sizeof(SDL_Plot));
  if (plot == NULL) {
    fprintf(stderr, "Error allocating!\n");
    exit(1);
  }

  plot->dataN = pointCount;
  plot->dataX = malloc(sizeof(float) * plot->dataN);
  plot->dataY = malloc(sizeof(float) * plot->dataN);
  plot->displayPoints = malloc(sizeof(SDL_Point) * plot->dataN);

  plot->scaleY = 1;
  plot->scaleX = 1;

  plot->plotDims = plotDims;

  if (plot->dataX == 0 || plot->dataY == 0 || plot->displayPoints == 0) {
    fprintf(stderr, "Error allocating!\n");
    exit(1);
  }

  return plot;
}

void SDL_Plot_Destroy(SDL_Plot *plot) {
  free(plot->dataX);
  free(plot->dataY);
  free(plot->displayPoints);
  free(plot);
}

void SDL_Plot_RefreshData(SDL_Plot *plot) {
  uint32_t tmpX, tmpY;
  uint32_t minX = plot->plotDims.x;
  uint32_t minY = plot->plotDims.y;
  uint32_t maxX = minX + plot->plotDims.w;
  uint32_t maxY = minY + plot->plotDims.h;

  for (uint32_t i = 0; i < plot->dataN; i++) {
    tmpX = (plot->dataX[i] * plot->scaleX) + minX;
    tmpY = maxY - (plot->dataY[i] * plot->scaleY);

    if (tmpX > maxX)
      tmpX = maxX;
    if (tmpY > maxY)
      tmpY = maxY;
    if (tmpX < minX)
      tmpX = minX;
    if (tmpY < minY)
      tmpY = minY;

    plot->displayPoints[i].x = tmpX;
    plot->displayPoints[i].y = tmpY;
  }
}

void SDL_Plot_Autoscale(SDL_Plot *plot) {
  float max_x_val = plot->dataX[0], max_y_val = plot->dataY[0];
  float min_x_val = plot->dataX[0], min_y_val = plot->dataY[0];
  uint32_t max_x_i = 0, max_y_i = 0;
  uint32_t min_x_i = 0, min_y_i = 0;

  for (uint32_t i = 1; i < plot->dataN; i++) {
    if (plot->dataX[i] > max_x_val) {
      max_x_val = plot->dataX[i];
      max_x_i = i;
    } else if (plot->dataX[i] < min_x_val) {
      min_x_val = plot->dataX[i];
      min_x_i = i;
    }

    if (plot->dataY[i] > max_y_val) {
      max_y_val = plot->dataY[i];
      max_y_i = i;
    } else if (plot->dataY[i] < min_y_val) {
      min_y_val = plot->dataY[i];
      min_y_i = i;
    }
  }

  // Now the scale will bring the points from 0 to 1
  plot->scaleX = 1.0 / fabs(max_x_val - min_x_val);
  plot->scaleY = 1.0 / fabs(max_y_val - min_y_val);

  // Now match to the window heigth/width
  plot->scaleX *= (float)plot->plotDims.w;
  plot->scaleY *= (float)plot->plotDims.h;
}

void SDL_Plot_RenderData(SDL_Plot *plot, SDL_Renderer *rend) {

  SDL_SetRenderDrawColor(rend, 0, 0, 0, 255);
  SDL_RenderClear(rend);

  // Set draw color to green
  SDL_SetRenderDrawColor(rend, 0, 255, 0, 255);

  // Draw multiple filled rectangles at once
  SDL_RenderDrawPoints(rend, plot->displayPoints, plot->dataN);

  // Present the renderer
  SDL_RenderPresent(rend);
}
