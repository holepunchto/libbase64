#include <assert.h>
#include <string.h>
#include <utf.h>

#include <base64.h>

#define test_decode_length(string, expected) \
  { \
    size_t string_len = strlen(string); \
    size_t buffer_len = 0; \
    int err = base64_decode_utf8((utf8_t *) string, string_len, NULL, &buffer_len); \
    assert(err == 0); \
    assert(buffer_len == expected); \
  };

#define test_decode_length_invalid(string) \
  { \
    size_t string_len = strlen(string); \
    size_t buffer_len = 0; \
    int err = base64_decode_utf8((utf8_t *) string, string_len, NULL, &buffer_len); \
    assert(err != 0); \
  };

#define test_decode_length_invalid_utf16le(...) \
  { \
    utf16_t string[] = __VA_ARGS__; \
    size_t string_len = sizeof(string) / sizeof(utf16_t); \
    size_t buffer_len = 0; \
    int err = base64_decode_utf16le(string, string_len, NULL, &buffer_len); \
    assert(err != 0); \
  };

int
main() {
  test_decode_length("YQ==", 1);
  test_decode_length("YWI=", 2);
  test_decode_length("YWJj", 3);
  test_decode_length("YWJjZA==", 4);
  test_decode_length("YWJjZGU=", 5);
  test_decode_length("YQ", 1);
  test_decode_length("YWI", 2);
  test_decode_length("YWJjZA", 4);

  // Padding is only allowed at the end
  test_decode_length_invalid("=WJj");
  test_decode_length_invalid("YW=j");
  test_decode_length_invalid("YQ=j");
  test_decode_length_invalid("Y===");
  test_decode_length_invalid("====");
  test_decode_length_invalid("YWJj=WJj");

  // Padding is only allowed when the length is a multiple of 4
  test_decode_length_invalid("YQ=");
  test_decode_length_invalid("==");
  test_decode_length_invalid("YWJjYQ=");

  test_decode_length_invalid_utf16le({'Y', 'W', '=', 'j'});
  test_decode_length_invalid_utf16le({'Y', 'Q', '='});
}
