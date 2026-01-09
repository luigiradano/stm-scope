#include "../inc/sdl_plot.h"
#include <SDL2/SDL_render.h>

SDL_Plot *SDL_Plot_Init(uint32_t pointCount, SDL_Rect plotDims) {
  SDL_Plot *plot = NULL;

  plot = (SDL_Plot *)malloc(sizeof(SDL_Plot));
  if (plot == NULL) {
    fprintf(stderr, "Error allocating!\n");
    exit(1);
  }

  plot->dataN = pointCount;
  plot->dataX = (float *)malloc(sizeof(float) * plot->dataN);
  plot->dataY = (float *)malloc(sizeof(float) * plot->dataN);
  plot->displayPoints = (SDL_Point *)malloc(sizeof(SDL_Point) * plot->dataN);

  plot->scaleY = 1;
  plot->scaleX = 1;
  plot->offstX = 0;
  plot->offstY = 0;
  plot->divEndPoints = NULL;
  plot->divStartPoints = NULL;

  plot->plotDims = plotDims;

  plot->xAxisRect =
      (SDL_Rect){plot->plotDims.x, plot->plotDims.y + plot->plotDims.h / 2,
                 plot->plotDims.w, 3};

  plot->yAxisRect = (SDL_Rect){plot->plotDims.x + plot->plotDims.w / 2,
                               plot->plotDims.y, 3, plot->plotDims.h};

  SDL_Plot_SetDivs(plot, 10, 10);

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
  free(plot->divStartPoints);
  free(plot->divEndPoints);
  free(plot);
}

void SDL_Plot_RefreshData(SDL_Plot *plot) {
  uint32_t tmpX, tmpY;
  uint32_t minX = plot->plotDims.x;
  uint32_t minY = plot->plotDims.y;
  uint32_t maxX = minX + plot->plotDims.w;
  uint32_t maxY = minY + plot->plotDims.h;

  for (uint32_t i = 0; i < plot->dataN; i++) {
    tmpX = (plot->dataX[i] * plot->scaleX + plot->offstX) + minX;
    tmpY = maxY - (plot->dataY[i] * plot->scaleY + plot->offstY);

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

  for (uint32_t i = 1; i < plot->dataN; i++) {
    if (plot->dataX[i] > max_x_val) {
      max_x_val = plot->dataX[i];
    } else if (plot->dataX[i] < min_x_val) {
      min_x_val = plot->dataX[i];
    }

    if (plot->dataY[i] > max_y_val) {
      max_y_val = plot->dataY[i];
    } else if (plot->dataY[i] < min_y_val) {
      min_y_val = plot->dataY[i];
    }
  }

  // Now the scale will bring the points from 0 to 1
  plot->scaleX = 1.0 / fabs(max_x_val - min_x_val);
  plot->scaleY = 1.0 / fabs(max_y_val - min_y_val);

  // Now match to the window heigth/width
  plot->scaleX *= (float)plot->plotDims.w;
  plot->scaleY *= (float)plot->plotDims.h;
}

void SDL_Plot_Autocenter(SDL_Plot *plot) {
  float max_x_val = plot->dataX[0], max_y_val = plot->dataY[0];
  float min_x_val = plot->dataX[0], min_y_val = plot->dataY[0];

  for (uint32_t i = 1; i < plot->dataN; i++) {
    if (plot->dataX[i] > max_x_val) {
      max_x_val = plot->dataX[i];
    } else if (plot->dataX[i] < min_x_val) {
      min_x_val = plot->dataX[i];
    }

    if (plot->dataY[i] > max_y_val) {
      max_y_val = plot->dataY[i];
    } else if (plot->dataY[i] < min_y_val) {
      min_y_val = plot->dataY[i];
    }
  }

  // Now match to the window heigth/width
  plot->offstX = (float)min_x_val * plot->scaleX;
  plot->offstY = -(float)min_y_val * plot->scaleY;
}

void SDL_Plot_RenderData(SDL_Plot *plot, SDL_Renderer *rend) {

  SDL_SetRenderDrawColor(rend, 0, 0, 0, 255);
  SDL_RenderClear(rend);

  // Set draw color to green
  SDL_SetRenderDrawColor(rend, 0, 255, 0, 255);

  // Draw data points
  // SDL_RenderDrawPoints(rend, plot->displayPoints, plot->dataN);
  SDL_RenderDrawLines(rend, plot->displayPoints, plot->dataN - 1);

  // Draw divisions
  SDL_SetRenderDrawColor(rend, 80, 80, 80, 255);
  for (uint32_t i = 0; i < plot->xDivs + plot->yDivs; i++) {
    SDL_RenderDrawLine(rend, plot->divStartPoints[i].x,
                       plot->divStartPoints[i].y, plot->divEndPoints[i].x,
                       plot->divEndPoints[i].y);
  }

  // Draw Axis
  SDL_SetRenderDrawColor(rend, 120, 120, 120, 255);
  SDL_RenderFillRect(rend, &plot->xAxisRect);
  SDL_RenderFillRect(rend, &plot->yAxisRect);

  // Present the renderer
  SDL_RenderPresent(rend);
}

void SDL_Plot_SetDivs(SDL_Plot *plot, uint8_t xDivs, uint8_t yDivs) {
  uint32_t xStep = (float)plot->plotDims.w / (float)xDivs;
  uint32_t yStep = (float)plot->plotDims.h / (float)yDivs;

  plot->xDivs = xDivs;
  plot->yDivs = yDivs;

  free(plot->divStartPoints);
  free(plot->divEndPoints);

  plot->divStartPoints =
      (SDL_Point *)malloc(sizeof(SDL_Point) * (xDivs + yDivs));
  plot->divEndPoints = (SDL_Point *)malloc(sizeof(SDL_Point) * (xDivs + yDivs));

  for (uint32_t i = 0; i < xDivs; i++) {
    plot->divStartPoints[i].x = plot->plotDims.x + (i + 1) * xStep;
    plot->divStartPoints[i].y = plot->plotDims.y;

    plot->divEndPoints[i].x = plot->divStartPoints[i].x;
    plot->divEndPoints[i].y = plot->plotDims.y + plot->plotDims.h;
  }
  for (uint32_t i = 0; i < yDivs; i++) {
    plot->divStartPoints[i + xDivs].x = plot->plotDims.x;
    plot->divStartPoints[i + xDivs].y = plot->plotDims.y + (i + 1) * yStep;

    plot->divEndPoints[i + xDivs].x = plot->plotDims.x + plot->plotDims.w;
    plot->divEndPoints[i + xDivs].y = plot->divStartPoints[i + xDivs].y;
  }
}
