#include "s21_grep.h"

#include "../common/common.h"

int main(int argc, char* argv[]) {
  int options[8] = {0, 0, 0, 0,
                    0, 0, 0, 0};  // -e, -i, -v, -c, -l, -n === ДОП -h, -s
  int* fileArgList = malloc(sizeof(int) * argc);
  int* patternArgList = malloc(sizeof(int) * argc);
  int fileCount, patternCount = 0;

  int optionError = parseOPtions(argc, argv, options, fileArgList,
                                 patternArgList, &fileCount, &patternCount);

  if (!optionError) {
    grep(argv, options, fileArgList, patternArgList, fileCount, patternCount);
  }

  free(fileArgList);
  free(patternArgList);

  return 0;
}

int parseOPtions(int argc, char* argv[], int* options, int* fileArgList,
                 int* patternArgList, int* fileC, int* patternC) {
  int optionError = 0;
  int nextIsAPattern = 0;
  int fileCount = 0;
  int patternCount = 0;

  for (int i = 1; i < argc; i++) {
    if (!strcmp(argv[i], "-e")) {
      options[0] += 1;
      nextIsAPattern = 1;
    } else if (!strcmp(argv[i], "-i"))
      options[1] = 1;
    else if (!strcmp(argv[i], "-v"))
      options[2] = 1;
    else if (!strcmp(argv[i], "-c"))
      options[3] = 1;
    else if (!strcmp(argv[i], "-l"))
      options[4] = 1;
    else if (!strcmp(argv[i], "-n"))
      options[5] = 1;
    else if (!strcmp(argv[i], "-h"))
      options[6] = 1;
    else if (!strcmp(argv[i], "-s"))
      options[7] = 1;
    else if (argv[i][0] == '-') {
      noSuchOption("grep", argv[i]);
      optionError = 1;
    } else if (nextIsAPattern) {
      patternArgList[patternCount] = i;
      patternCount++;
      nextIsAPattern = 0;
    } else {
      fileArgList[fileCount] = i;
      fileCount++;
    }
  }

  if (options[0] == 0) {
    patternArgList[0] = fileArgList[0];
    moveListOneLeft(fileArgList, fileCount);
    patternCount = 1;
    fileCount -= 1;
  }

  if (nextIsAPattern) {
    noPatternError();
    optionError = 1;
  }

  *patternC = patternCount;
  *fileC = fileCount;

  return optionError;
}

void noPatternError() { printf("grep: option requires an argument -- 'e'"); }

void moveListOneLeft(int* fileArgList, int fileCount) {
  int* temp = malloc(sizeof(int) * fileCount);
  for (int i = 0; i < fileCount - 1; i++) {
    temp[i] = fileArgList[i + 1];
  }
  for (int i = 0; i < fileCount - 1; i++) {
    fileArgList[i] = temp[i];
  }
  free(temp);
}

void grep(char* argv[], int* options, int* fileArgList, int* patternArgList,
          int fileCount, int patternCount) {
  int printFileName = 0;
  for (int i = 0; i < fileCount; i++) {
    if (fileIsNotNull(argv[fileArgList[i]])) {
      printFileName = (fileCount > 1) && !options[6];
      processOneFile(argv, argv[fileArgList[i]], options, patternArgList,
                     patternCount, printFileName);
    } else if (!options[7])
      noSuchFile("grep", argv[fileArgList[i]]);
  }
}

void processOneFile(char* argv[], char* filename, int* options,
                    int* patternArgList, int patternCount, int printFileName) {
  FILE* file = fopen(filename, "r");
  char* line = NULL;
  size_t len = 0;
  size_t read;
  int matchDetected;
  int lineCount = 1;
  int matchCount = 0;

  while ((read = getline(&line, &len, file)) != (long unsigned int)-1) {
    matchDetected = 0;
    for (int i = 0; i < patternCount; i++) {
      if (hasAMatch(line, argv[patternArgList[i]], options[1])) {
        matchDetected = 1;
      }
    }
    if (options[2]) matchDetected = !matchDetected;

    matchCount += matchDetected;
    if (matchDetected && !options[3] && !options[4])
      printLine(line, filename, lineCount, options[5], printFileName);

    lineCount++;
  }
  free(line);

  if (options[4] && matchCount)
    printf("%s\n", filename);
  else if (options[3] && printFileName)
    printf("%s:%d\n", filename, matchCount);
  else if (options[3])
    printf("%d\n", matchCount);

  fclose(file);
}

int hasAMatch(char* line, char* expression, int iflag) {
  regex_t regex;
  int reti;
  int hasAMatch = 0;

  if (iflag)
    reti = regcomp(&regex, expression, REG_ICASE);
  else
    reti = regcomp(&regex, expression, 0);

  reti = regexec(&regex, line, 0, NULL, 0);
  if (!reti) hasAMatch = 1;
  regfree(&regex);

  return hasAMatch;
}

void printLine(char* line, char* fileName, int lineCount, int countFlag,
               int printFileName) {
  if (printFileName) printf("%s:", fileName);
  if (countFlag) printf("%d:", lineCount);

  char ch;
  for (int i = 0; i < (int)strlen(line); i++) {
    ch = line[i];
    putc(ch, stdout);
  }
  if (ch != '\n') putc('\n', stdout);
}
