#ifndef BARDLIB_H_
#define BARDLIB_H_ 1

// includes
#include <stdint.h>
#include <stddef.h>

// macro config
#define BARD_WRAP

// macro define
#define S(literal) (String){.buffer=(literal), .length=strlen(literal)}

#define KB(num) (1024u * (num))
#define MB(num) (1024u * 1024u * (num))

#define IFNOT_RETURN(condition) do {if (!(condition)) return false;} while (0)
#define IFNOT_CRASH(condition) do {if (!(condition)) trap();} while(0)

#define internal static
#define global static

// structs + enums + unions + typedefs
typedef struct String {
    char *buffer;
    int32_t length;
} String;

typedef struct String_Builder {
    char* buffer;
    int64_t capacity;
    int64_t length;
} String_Builder;


// functions
BARD_WRAP void trap();
BARD_WRAP bool read_entire_file(const char *in_file_path, int64_t *in_out_buffer_capacity, char* in_out_buffer, int64_t *in_out_file_length);
BARD_WRAP bool sb_push_char(String_Builder *sb, char ch);
BARD_WRAP bool sb_push_cstr(String_Builder *sb, char *buffer);
BARD_WRAP bool sb_push_string(String_Builder *sb, String *s);

#ifdef BARDLIB_IMPLEMENTATION
    #define CRT_USE // temporary?
    #ifdef CRT_USE
        #include "bardlib_crt.c"
    #endif
#endif

#endif // BARDLIB_H_
