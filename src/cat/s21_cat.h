#define _POSIX_C_SOURCE 201700L
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int optionParcer(char* arg, int* options);
void outputFile(char* filename, int* options, int* lineCount);
void outputLine(char* line, int* options, int* lineCount);