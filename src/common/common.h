#define _POSIX_C_SOURCE 201700L
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int fileIsNotNull(char* filename);
void noSuchFile(char* command, char* filename);
void noSuchOption(char* command, char* filename);