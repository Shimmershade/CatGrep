#define _POSIX_C_SOURCE 201700L
#include <regex.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int parseOPtions(int argc, char* argv[], int* options, int* fileArgList,
                 int* patternArgList, int* fileC, int* patternC);
void noPatternError();
void moveListOneLeft(int* fileArgList, int fileCount);
void grep(char* argv[], int* options, int* fileArgList, int* patternArgList,
          int fileCount, int patternCount);
void processOneFile(char* argv[], char* filename, int* options,
                    int* patternArgList, int patternCount, int printFileName);
int hasAMatch(char* line, char* expression, int iflag);
void printLine(char* line, char* fileName, int lineCount, int countFlag,
               int printFileName);