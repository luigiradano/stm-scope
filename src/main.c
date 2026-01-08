#include "../inc/sdl_handle.h"
#include "/home/luigi/CSerialPort/bindings/c/cserialport.h"
#include <SDL2/SDL.h>

int main() {
  initSDL(720, 480);

  while (!checkQuitEvent())
    ;

  quitSDL();
  return 0;
}
