#include <ctype.h>
#include <stdlib.h>

int         puts2(const char* str);
const char* strchr2(const char* str, char symbol);
size_t      strlen2(const char* str);
char*       strncat2(char* dest, const char* src, size_t n);
char*       strcat2(char* dest, const char* src);
int         atoi2(const char* str);
char*       fgets2(char* str, size_t n, FILE* file);
char*       strcpy2(char* dest, const char* src);
char*       strdup2(const char* str);
size_t      getline2(char** lineptr, size_t* n, FILE* file);
void        trim(char str[]);
void        removeChar(char str[], char c);
wchar_t*    getlineWchar(FILE* file);
void        wtrim(wchar_t str[]);
void        wremoveChar(wchar_t str[], wchar_t c);
size_t      countSymbol(wchar_t* str, wchar_t symbol);
size_t      replaceSymbol(wchar_t* str, wchar_t from, wchar_t to);