#include "../inc/sdl_handle.h"
#include "../inc/sdl_plot.h"
#include "/home/luigi/CSerialPort/bindings/c/cserialport.h"
#include "math.h"
#include <SDL2/SDL.h>
#include <stdlib.h>

#define POINTS 10000
void onReadEvent(i_handle_t handle, const char *portName,
                 unsigned int readBufferLen) {
  if (readBufferLen > 0) {
    char *data = (char *)malloc(readBufferLen + 1); // '\0'

    if (data) {
      // read
      int recLen = CSerialPortReadData(handle, data, readBufferLen);

      if (recLen > 0) {
        data[recLen] = '\0';

        char *hexStr = (char *)malloc(5 * recLen + 1); // 0xAB

        printf("%s - Length: %d, Str: %s\n", portName, recLen, data);

        if (hexStr) {
          free(hexStr);
          hexStr = NULL;
        }

        // return receive data
        CSerialPortWriteData(handle, data, recLen);
      }

      free(data);
      data = NULL;
    }
  }
}

int main() {
  initSDL(720, 480);
  SDL_Plot *plot;
  i_handle_t handle = 0;
  CSerialPortConnectReadEvent(handle, onReadEvent);

  CSerialPortInit(handle,
                  "/dev/ttyACM0", // windows:COM1 Linux:/dev/ttyS0
                  9600,           // baudrate
                  ParityNone,     // parity
                  DataBits8,      // data bit
                  StopOne,        // stop bit
                  FlowNone,       // flow
                  4096            // read buffer size
  );
  CSerialPortSetReadIntervalTimeout(handle, 0); // read interval timeout

  CSerialPortOpen(handle);

  printf("Open %s %s\n", "/dev/ttyACM0",
         1 == CSerialPortIsOpen(handle) ? "Success" : "Failed");
  printf("Code: %d, Message: %s\n", CSerialPortGetLastError(handle),
         CSerialPortGetLastErrorMsg(handle));

  plot = SDL_Plot_Init(POINTS, (SDL_Rect){0, 0, 720, 480});

  for (int i = 0; i < POINTS; i++) {
    plot->dataX[i] = (float)i * 0.03;
    // plot->dataX[i] = 1023 * (float)rand() / (float)RAND_MAX;
    // Adding 1/n amplitude scaling
    plot->dataY[i] = (1.0f / 1.0f) * sinf(plot->dataX[i] * 2 * 3.14 * 1E2) +
                     (1.0f / 3.0f) * sinf(plot->dataX[i] * 2 * 3.14 * 3E2) +
                     (1.0f / 5.0f) * sinf(plot->dataX[i] * 2 * 3.14 * 5E2) +
                     (1.0f / 7.0f) * sinf(plot->dataX[i] * 2 * 3.14 * 7E2) +
                     (1.0f / 9.0f) * sinf(plot->dataX[i] * 2 * 3.14 * 9E2) +
                     (1.0f / 11.0f) * sinf(plot->dataX[i] * 2 * 3.14 * 11E2) +
                     (1.0f / 13.0f) * sinf(plot->dataX[i] * 2 * 3.14 * 13E2) +
                     (1.0f / 15.0f) * sinf(plot->dataX[i] * 2 * 3.14 * 15E2) +
                     (1.0f / 17.0f) * sinf(plot->dataX[i] * 2 * 3.14 * 17E2);
  }

  //  plot->scaleX = 10;
  //  plot->scaleY
  SDL_Plot_Autoscale(plot);
  SDL_Plot_Autocenter(plot);
  printf("Scale X: %.2f Scale Y :%2.f\n", plot->scaleX, plot->scaleY);
  printf("Ofst X: %.2f Ofst Y :%2.f\n", plot->offstX, plot->offstY);
  SDL_Plot_RefreshData(plot);

  while (!checkQuitEvent()) {
    SDL_Plot_RenderData(plot, getRendSDL());
  }

  CSerialPortDisconnectReadEvent(handle);

  CSerialPortFree(handle);
  SDL_Plot_Destroy(plot);
  quitSDL();
  return 0;
}
