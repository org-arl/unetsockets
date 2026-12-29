/* With UNET_NO_SHORT_NAMES, the short names stay free for the program. */

#define UNET_NO_SHORT_NAMES
#include <unetsocket.h>

typedef int DatagramReq;
typedef int Message;
typedef int Gateway;
enum { Priority_HIGH, Protocol_USER, Services_DATAGRAM, MimeType_TEXT };

int main(void) {
  unet_DatagramReq *req = unet_new_DatagramReq(.to = 1, .priority = unet_Priority_HIGH);
  DatagramReq mine = unet_Protocol_USER;
  return req->to == 1 && mine == 32 ? 0 : 1;
}
