#include "./sdl_handle.h"
#include <stdint.h>

#ifndef SDL_PLOT_INC
#define SDL_PLOT_INC

typedef struct {
  float *dataX; // Points on the x axis
  float *dataY; // Points on the y axis
  float scaleY; // How much to zoom on the Y axis
  float scaleX; // How much to zoom on the X axis
  float offstX;
  float offstY;

  uint8_t xDivs;        // How many divisions to show on x axis
  uint8_t yDivs;        // How many divisions to show on y axis
  uint8_t divIntensity; // How visible should the trace be?

  uint32_t dataN; // Number of points

  SDL_Rect plotDims; // Size and position of the plot on screen
  SDL_Rect xAxisRect;
  SDL_Rect yAxisRect;

  SDL_Point *displayPoints;  // Points to be drawn
  SDL_Point *divStartPoints; // Screen coordinates where the division should
                             // start to be drawn
  SDL_Point
      *divEndPoints; // Screen coordinates where the division line should end

} SDL_Plot;

/**
 *  @brief  Initalize the sdl plot structure and allocates required memory
 *
 *  @param  pointCount  N` points to show on the plot
 *  @parm   plotDims    Rectangle which will contain the plot
 */
SDL_Plot *SDL_Plot_Init(uint32_t pointCount, SDL_Rect plotDims);

/**
 *  @brief  Call this to deallocate all elements of a plot
 */
void SDL_Plot_Destroy(SDL_Plot *plot);

/**
 *  @brief  This function updates the displayPoints to match the dataX/dataY
 * arrays. Computes the positions of the points taking into account the scale
 */
void SDL_Plot_RefreshData(SDL_Plot *plot);

/**
 *  @brief  Draw the data in displayPoints
 *
 *  @parm   rend    Renderer to be used for drawing
 */
void SDL_Plot_RenderData(SDL_Plot *plot, SDL_Renderer *rend);

/**
 *  @brief Setter for the scale of the plot
 */
void SDL_PLot_SetScaleX(SDL_Plot *plot, float scale);
void SDL_PLot_SetScaleY(SDL_Plot *plot, float scale);

/**
 *  @brief  Adjust the scale to make all displayed values shown (scale sets max
 * amplitude to size of the viewport)
 * */
void SDL_Plot_Autoscale(SDL_Plot *plot);

/**
 *  @brief  Adjust the offset to show the data on the viewport
 */
void SDL_Plot_Autocenter(SDL_Plot *plot);

/**
 *  @brief  Set a new value for the divisions and update the drawn points
 */
void SDL_Plot_SetDivs(SDL_Plot *plot, uint8_t xDivs, uint8_t yDivs);
#endif
