#define _POSIX_C_SOURCE 201700L
#include <stdio.h>

int main() {
  FILE* file = fopen("test.txt", "w");
  fprintf(file, "heh\n\n\n\tffds\n\fdgd\r\nsdcds\t\t\t\esdfkfj\newwe43r\nerrt");
  fclose(file);
  return 0;
}