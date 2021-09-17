#include <stdlib.h>
#include <stdbool.h>

typedef struct { size_t length; char* buffer; } strbuf;

char cache;
void cache_fifth_char(strbuf* str) { cache = str->buffer[4]; }

main() {
  size_t len;
  strbuf* str = strbuf_alloate(len);
  cache_fifth_char(str);
}
