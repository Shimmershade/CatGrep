#include "common.h"

int fileIsNotNull(char* filename) {
  int fileIsOk = 0;
  FILE* file = fopen(filename, "r");
  if (file != NULL) {
    fileIsOk = 1;
    fclose(file);
  }
  return fileIsOk;
}

void noSuchFile(char* command, char* filename) {
  printf("%s: %s: No such file or directory\n", command, filename);
}

void noSuchOption(char* command, char* option) {
  printf("%s: invalid option -- '%s'\n", command, option);
}