#include <stdlib.h>
#include <stdbool.h>

typedef struct { size_t length; char* buffer; } strbuf;

char cache;
void cache_fifth_char(strbuf* str) { cache = str->buffer[4]; }

strbuf* strbuf_allocate(size_t length) {
  strbuf* str = malloc(sizeof(strbuf));
  if (str == NULL) return NULL;
  str->length = length;
  str->buffer = malloc(length);
  return str;
}

strbuf* strbuf_is_valid(strbuf* str) {
  if (str == NULL) return false;
  if (str->buffer == NULL) return false;
  return true;
}

main() {
  size_t len;
  strbuf* str = strbuf_allocate(len);

  __CPROVER_assume(len > 4);
  __CPROVER_assume(strbuf_is_valid(str));

  cache_fifth_char(str);

  __CPROVER_assume(strbuf_is_valid(str));

}
