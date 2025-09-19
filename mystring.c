#include <ctype.h>
#include <stdlib.h>
#include <assert.h>
#include <stdio.h>
#include <wchar.h>
#include "mystring.h"

int puts2(const char* str) {
    int ret = 0;
    while(*str != '\0') {
        putchar(*(str++));
        ret++;
    }
    putchar('\n');
    return ret;
}

const char* strchr2(const char* str, char symbol) {
    while(*str != '\0') {
        if(*str == symbol) return str;
        str++;
    }
    return NULL;
}

size_t strlen2(const char* str) {
    size_t len = 0;

    while(*(str++) != '\0') len++;
    
    return len;
}

char* strncat2(char* dest, const char* src, size_t n) {
    char* ret = dest;
    
    dest += strlen2(dest);
    char* end = dest + n;

    while(*src != '\0' && dest < end) *(dest++) = *(src++);
    *dest = '\0';
    return ret;
}

char* strcat2(char* dest, const char* src) {
    char* ret = dest;
    dest += strlen2(dest);

    while(*src != '\0') *(dest++) = *(src++);
    return ret;
}

int atoi2(const char* str) {
    int num = 0;
    int sign = +1;
    while(isspace(*str) || *str == '-' || *str == '+') {
        if(*str == '-') sign = -1;
        str++;
    }
    while(isdigit(*str)) {
        num *= 10;
        num += (*str++) - '0';
    }

    return num * sign;
}

char* fgets2(char* str, size_t n, FILE* file) {
    char* ret = str;
    char* end = str + n;
    char c = 0;
    while(str < end && (c = (char) getc(file)) != EOF && c != '\n' && c != '\0') *(str++) = c;

    *str = '\0';
    return ret;
}

char* strcpy2(char* dest, const char* src) {
    char* ret = dest;
    
    do{
        *(dest++) = *(src);
    }
    while(*(src++) != '\0');

    return ret;
}

char* strdup2(const char* str) {
    char* dest = (char*) calloc(strlen2(str)+1, sizeof(char));
    
    return strcpy2(dest, str);
}

void removeChar(char str[], char c) {
	int to = 0;

	for (size_t from = 0; str[from] != '\0'; from ++) {
		if(str[from] != c) str[to++] = str[from]; 
	}

	str[to] = '\0';
}

void trim(char str[]) {
    removeChar(str, ' ');
    removeChar(str, '\t');
    removeChar(str, '\n');
}

void wremoveChar(wchar_t str[], wchar_t c) {
	size_t to = 0;

	for (size_t from = 0; str[from] != L'\0'; from ++) {
		if(str[from] != c) str[to++] = str[from]; 
	}

	str[to] = L'\0';
}

void wtrim(wchar_t str[]) {
    size_t from = 0, to = 0;

    for(;isspace(str[from]); from++);
    for(; str[from] != L'\0' ; from++, to++) str[to] = str[from];

    str[to] = L'\0';
    if(to == 0) return;
    for(to = to-1; isspace(str[to]); to--) str[to] = '\0';
}

size_t getline2(char** lineptr, size_t* n, FILE* file) {
    const size_t BLOCK_SIZE = 5;

    assert(lineptr != NULL);

    if(n == NULL || *lineptr == NULL) {
        *lineptr = (char*) malloc(BLOCK_SIZE); // calloc
    }

    size_t sz = 0;
    size_t maxsz = BLOCK_SIZE;
    char c = 0;

    char* ptr = *lineptr;

    while((c = (char) getc(file)) != '\n') {
        *(ptr + (sz++)) = c;

        if(sz >= maxsz-1) {
            ptr = (char*) realloc(ptr, maxsz + BLOCK_SIZE);
            maxsz += BLOCK_SIZE;
        }
    }

    *(ptr + sz) = '\0';

    *lineptr = ptr;

    return sz;
    
}

wchar_t* getlineWchar(FILE* file) {
    const size_t BLOCK_SIZE = 5;

    wchar_t* lineptr = (wchar_t*) malloc(BLOCK_SIZE*sizeof(wchar_t)); // calloc
    
    size_t sz = 0;
    size_t maxsz = BLOCK_SIZE;
    wchar_t c = 0;

    wchar_t* ptr = lineptr;
    
    while((c = (wchar_t) getwc(file)) != L'\n' && c != EOF) {
        *(ptr + (sz++)) = c;

        if(sz >= maxsz-1) {
            ptr = (wchar_t*) realloc(ptr, (maxsz + BLOCK_SIZE)*sizeof(wchar_t));
            maxsz += BLOCK_SIZE;
        }
    }

    if(!sz && c != L'\n') {
        free(lineptr);
        return NULL;
    }

    *(ptr + sz) = '\0';

    lineptr = ptr;

    return lineptr;
    
}

size_t countSymbol(wchar_t* str, wchar_t symbol) {
    size_t count = 0;
    
    for(size_t i = 0; str[i] != '\0'; i++) if(str[i] == symbol) count ++;
    return count;
}

size_t replaceSymbol(wchar_t* str, wchar_t from, wchar_t to){
    size_t count = 0;
    
    for(size_t i = 0; str[i] != '\0'; i++) if(str[i] == from) {str[i] = to; count++;}
    return count;
}