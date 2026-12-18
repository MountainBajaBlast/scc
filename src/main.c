#include "parser/parse.h"
#include "lex.h"
#include <stdlib.h>
#include <stdio.h>

int main(int argc, char **argv)
{

  
  if (argc < 2) {
      fprintf(stderr, "Usage: %s <path>\n", argv[0]);
      return 64;
   }

  const char *path = argv[1];
  FILE* file = fopen(path, "rb");

  if (file == NULL) {
    fprintf(stderr, "Could not open file \"%s\".\n", path);
    exit(74);
  }

  fseek(file, 0L, SEEK_END);
  size_t fileSize = ftell(file);
  rewind(file);

  char* source = (char*)malloc(fileSize + 1);
  if(source == NULL) {
	fprintf(stderr, "Ошибка памяти\n");
	exit(74);
  }


  size_t bytesRead = fread(source, sizeof(char), fileSize, file);
  source[bytesRead] = '\0';
  fclose(file);

  CreateScanner(source);
  DeclArr ast = ParseFile();
  PrintFile(&ast);
  FreeFile(&ast);
  free(source);
  return 0;
}
