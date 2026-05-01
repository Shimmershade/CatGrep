#include "s21_cat.h"

#include "../common/common.h"

int main(int argc, char* argv[]) {
  int options[6] = {0, 0, 0, 0, 0, 0};  // b, e, n, s, t, v
  int optionError = 0;
  int lineCount = 1;

  int* fileArgList = malloc(sizeof(int) * argc);
  int fileCount = 0;

  for (int i = 1; i < argc; i++) {
    if ((argv[i][0] == '-') && !optionError) {
      optionError = optionParcer(argv[i], options);

      if (optionError) {
        noSuchOption("cat", argv[i]);
      }
    } else {
      fileArgList[fileCount] = i;
      fileCount++;
    }
  }

  for (int j = 0; j < fileCount; j++) {
    if (fileIsNotNull(argv[fileArgList[j]]) && !optionError) {
      outputFile(argv[fileArgList[j]], options, &lineCount);
    } else if (!optionError) {
      noSuchFile("cat", argv[fileArgList[j]]);
    }
  }

  free(fileArgList);

  return 0;
}

int optionParcer(char* arg, int* options) {
  int optionError = 0;

  if (strcmp(arg, "-b") == 0 || strcmp(arg, "--number-nonblank") == 0) {
    options[0] = 1;
  } else if (strcmp(arg, "-E") == 0)
    options[1] = 1;
  else if (strcmp(arg, "-e") == 0) {
    options[1] = 1;
    options[5] = 1;
  } else if (strcmp(arg, "-n") == 0 || strcmp(arg, "--number") == 0)
    options[2] = 1;
  else if (strcmp(arg, "-s") == 0 || strcmp(arg, "--squeeze-blank") == 0)
    options[3] = 1;
  else if (strcmp(arg, "-T") == 0)
    options[4] = 1;
  else if (strcmp(arg, "-t") == 0) {
    options[4] = 1;
    options[5] = 1;
  } else if (strcmp(arg, "-v") == 0)
    options[5] = 1;
  else
    optionError = 1;

  return optionError;
}

void outputFile(char* filename, int* options, int* lineCount) {
  FILE* file = fopen(filename, "r");
  char* line = NULL;
  size_t len = 0;
  size_t read;

  int skipLineIfEmpty = 0;
  int lineIsEmpty = 0;
  int printThisLine = 1;

  while ((read = getline(&line, &len, file)) != (long unsigned int)-1) {
    printThisLine = 1;
    if (strcmp(line, "\n") == 0)
      lineIsEmpty = 1;
    else
      lineIsEmpty = 0;

    if (options[3] && skipLineIfEmpty) {
      if (lineIsEmpty) {
        printThisLine = 0;
      } else
        skipLineIfEmpty = 0;
    } else if (options[3] && lineIsEmpty) {
      skipLineIfEmpty = 1;
    }

    if ((options[0] && !lineIsEmpty && printThisLine) ||
        (options[2] && printThisLine && !options[0])) {
      printf("     %d\t", *lineCount);
    }
    if (printThisLine) outputLine(line, options, lineCount);
    if (lineIsEmpty && options[0] && printThisLine) *lineCount -= 1;
  }
  free(line);
  fclose(file);
}

void outputLine(char* line, int* options, int* lineCount) {
  char ch;
  for (int i = 0; i < (int)strlen(line); i++) {
    ch = line[i];
    if (options[5] && (ch == '\0' || ch == '\a' || ch == '\b' || ch == '\v' ||
                       ch == '\f' || ch == '\r' || ch == '\e')) {
      ch += 64;
      fputc('^', stdout);
    }
    if (options[4] && ch == '\t') {
      ch += 64;
      fputc('^', stdout);
    }
    if (options[1] && ch == '\n') fputc('$', stdout);
    fputc(ch, stdout);
    if (ch == '\n') *lineCount += 1;
  }
}