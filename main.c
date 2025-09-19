#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <locale.h>
#include <wchar.h>
#include <assert.h>
#include <sys/stat.h>
#include <time.h>
#include "mystring.h"

// #define LINENUMBERS

enum sortMode {
    FRONT = 0,
    END = 1
};

wchar_t**   readText(FILE* f, size_t *sz);
void        printText(wchar_t** lines, size_t sz);
void        freeText(wchar_t** lines, size_t sz);
void        trimText(wchar_t** lines, size_t sz);
size_t      rmEmpty(wchar_t** lines, size_t sz);
size_t      readBuffer(FILE* f, wchar_t** buffer);
wchar_t**   linesFromBuffer(wchar_t* buffer, size_t sz, size_t* nlines);
size_t      getFileSize(FILE* f);
void        swap(void* va, void* vb, size_t sz);
void        bubble_sort(void*, size_t, size_t, __compar_fn_t);

const wchar_t* gl_punct_signs = L"!,.?;:[{]}()\"'~`»«—…";

int         iswpunct(wchar_t symbol);
int         byEnd(const void* va, const void* vb);
int         byFront(const void* va, const void* vb);

int (*sortfuncs[])(const void*, const void*) = {
    byFront, byEnd
};

int main(int argc, char* argv[]) {
    setlocale(LC_ALL, "");
    
    if(argc < 2) {printf("Specify input text file as parameter\n"); return 0;}
    FILE* f = fopen(    argv[1], "r");
    if(f==NULL) {printf("No such file or directory: %s\n", argv[1]);return 0;}

    enum sortMode sn = FRONT;
    if(argc >= 3) {
        switch(tolower(argv[2][0])) {
            case 'e':
                sn = END;
                break;
            default: case 'f':
                sn = FRONT;
                break;
        }
    }

    wchar_t* buffer = NULL;
    size_t sz = readBuffer(f, &buffer);
    
    wchar_t** lines = linesFromBuffer(buffer, sz, &sz);
    // wprintf(L"READ DONE lines=%p -> %ls\n", lines, lines[0]);

    trimText(lines, sz);
    sz = rmEmpty(lines, sz);

    clock_t start_time = clock();
    qsort(lines, sz, sizeof(wchar_t*), sortfuncs[sn]);
    clock_t end_time = clock();

    double millis = ((double) (end_time - start_time) * 1000) / CLOCKS_PER_SEC;

    
    
    printText(lines, sz);

    wprintf(L"\n\n\nСортировка заняла %lg мс\n", millis);

    // freeText(lines, sz); 
    free(buffer); free(lines);
}

wchar_t** linesFromBuffer(wchar_t* buffer, size_t sz, size_t* nlines_p) {
    assert(buffer);
    size_t lines_count = replaceSymbol(buffer, '\n', '\0');

    wprintf(L"Counting %d lines in text\n", lines_count);
    wchar_t* end = buffer + sz;

    wchar_t** lines = (wchar_t**) calloc(lines_count, sizeof(wchar_t*));

    size_t nlines = 0;
    for(; buffer < end; buffer = wcschr(buffer, '\0')+1) {
        // wprintf(L"BUFFER=%p\n", buffer);
        lines[nlines] = buffer;
        nlines++;
    }

    *nlines_p = nlines;

    return lines;
}

int iswpunct(wchar_t symbol) {
    for(const wchar_t* i = gl_punct_signs; *i > '\0'; i++) {
        if(symbol == *i) return 1;
    }
    return 0;
}

int byEnd(const void* va, const void* vb) {
    const wchar_t* a = *((const wchar_t* const*)va);
    const wchar_t* b = *((const wchar_t* const*)vb);

    size_t lena = wcslen(a);
    size_t lenb = wcslen(b);

    for(size_t xa = lena, xb = lenb; xa>0 && xb>0; xa--, xb--) {
        if(iswpunct(a[xa])) {
            xb++;
            continue;
        }
        if(iswpunct(b[xb])) {
            xa++;
            continue;
        }
        if(a[xa] > b[xb]) return +1;
        if(a[xa] < b[xb]) return -1;
    }
    return 0;
}

int byFront(const void* va, const void* vb) {
    const wchar_t* a = *((const wchar_t* const*)va);
    const wchar_t* b = *((const wchar_t* const*)vb);

    size_t lena = wcslen(a);
    size_t lenb = wcslen(b);

    for(size_t xa = 0, xb = 0; xa<lena && xb<lenb; xa++, xb++) {
        if(iswpunct(a[xa])) {
            xb--;
            continue;
        }
        if(iswpunct(b[xb])) {
            xa--;
            continue;
        }
        
        if(tolower(a[xa]) > tolower(b[xb])) return +1;
        if(tolower(a[xa]) < tolower(b[xb])) return -1;
    }
    return 0;
}

wchar_t** readText(FILE* f, size_t *sz) {
    assert(sz != NULL);

    size_t lines_cap = 16;
    wchar_t** lines = (wchar_t**) malloc(lines_cap * sizeof(wchar_t*));

    wchar_t* tmp = 0;
    *sz = 0;
    
    while((tmp = getlineWchar(f)) != NULL) {
        // wprintf(L"tmp = %ls\n", tmp);
        if(*sz >= lines_cap-1) lines = (wchar_t**) realloc(lines, (lines_cap *= 2) * sizeof(wchar_t*));

        lines[(*sz)++] = tmp;
    }
    
    return lines;
}

size_t getFileSize(FILE* f) {
    int fd = fileno(f);
    struct stat buf;

    fstat(fd, &buf);

    return (size_t) buf.st_size;
}

size_t readBuffer(FILE* f, wchar_t** buffer) {
    size_t file_sz = getFileSize(f);

    // wprintf(L"Reading file size: %d KB\n", file_sz >> 10);

    *buffer = (wchar_t*) calloc(file_sz + 1, sizeof(wchar_t));
    char* tmp = (char *) calloc(file_sz, sizeof(char));

    // wprintf(L"Allocated %d bytes\n", (file_sz + 1) << 2);

    size_t bytes_read = fread(tmp, 1, file_sz, f);

    if(!bytes_read) return 0;
    // wprintf(L"Read %d bytes\n", bytes_read);
    fclose(f);
    
    size_t wchars_read = mbstowcs(*buffer, tmp, (file_sz + 1) << 2);
    free(tmp);

    // wprintf(L"READED BUFFER: [%ls]\n", buffer);

    return wchars_read;
}

void printText(wchar_t** lines, size_t sz) {
    for(size_t i = 0; i < sz; i++) {
        #ifdef LINENUMBERS
            wprintf(L"[%d]->{%ls}\n", i, lines[i]);
        #else
            wprintf(L"%ls\n", lines[i]);
            
        #endif
    }
}

void freeText(wchar_t** lines, size_t sz) {
    for(size_t i = 0; i < sz; i++) {
        free(lines[i]);
    }
    free(lines);
}

void trimText(wchar_t** lines, size_t sz) {
    for(size_t i = 0; i < sz; i++) {
        wtrim(lines[i]);
    }
}

size_t rmEmpty(wchar_t** lines, size_t sz) {
    size_t from = 0, to = 0;

    for(; from<sz; from++) {
        if(wcslen(lines[from]) > 0) lines[to++] = lines[from];
        // else free(lines[from]);
    }

    return to;
}

void swap(void* va, void* vb, size_t sz) {
    char* a = (char*) va; 
    char* b = (char*) vb;

    for(size_t i = 0; i < sz; i++) {
        char tmp = a[i];
        a[i] = b[i];
        b[i] = tmp;
    }
}

void bubble_sort(void* arr, size_t nmemb, size_t size, __compar_fn_t compar) {
    for(size_t i = 0; i < nmemb; i++) {
        for(size_t j = 0; j < nmemb-1; j++) {
            
            if(compar((char*)arr+size*j, (char*)arr+size*(j+1)) == 1) {
                swap((char*)arr+size*j, (char*)arr+size*(j+1), size);
            } 
        }
    }
}