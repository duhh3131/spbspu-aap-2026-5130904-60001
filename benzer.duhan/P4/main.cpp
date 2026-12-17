#include <cctype>
#include <cstddef>
#include <cstdlib>
#include <iostream>

namespace benzer {

  constexpr std::size_t INITIAL_CAPACITY = 16;
  constexpr std::size_t SYMBOLS_COUNT = 256;

  char* readLine(std::istream& input)
  {
    std::size_t capacity = INITIAL_CAPACITY;
    std::size_t size = 0;
    char* str = static_cast< char* >(std::malloc(capacity));
    if (!str) {
      return nullptr;
    }

    char symbol = '\0';
    while (input.get(symbol) && symbol != '\n') {
      if (size + 1 == capacity) {
        capacity *= 2;
        char* const grown = static_cast< char* >(std::realloc(str, capacity));
        if (!grown) {
          std::free(str);
          return nullptr;
        }
        str = grown;
      }
      str[size++] = symbol;
    }

    if (input.bad() || (size == 0 && input.eof())) {
      std::free(str);
      return nullptr;
    }

    str[size] = '\0';
    return str;
  }

  char* findCommonSymbols(char* result, const char* first, const char* second)
  {
    bool in_second[SYMBOLS_COUNT] = {};
    for (std::size_t i = 0; second[i] != '\0'; ++i) {
      in_second[static_cast< unsigned char >(second[i])] = true;
    }

    std::size_t size = 0;
    for (std::size_t i = 0; first[i] != '\0'; ++i) {
      const unsigned char code = static_cast< unsigned char >(first[i]);
      if (in_second[code] && (std::isprint(code) || std::isspace(code))) {
        result[size++] = first[i];
        in_second[code] = false;
      }
    }

    result[size] = '\0';
    return result;
  }

  int hasRepeatingSymbols(const char* str)
  {
    bool seen[SYMBOLS_COUNT] = {};
    for (std::size_t i = 0; str[i] != '\0'; ++i) {
      const unsigned char code = static_cast< unsigned char >(str[i]);
      if (seen[code]) {
        return 1;
      }
      seen[code] = true;
    }
    return 0;
  }

}

int main()
{
  char* const input = benzer::readLine(std::cin);
  if (!input) {
    std::cerr << "Error: cannot read string\n";
    return 1;
  }

  const char second[] = "abc ef";
  char* const common = static_cast< char* >(std::malloc(sizeof(second)));
  if (!common) {
    std::cerr << "Error: memory allocation failed\n";
    std::free(input);
    return 1;
  }

  std::cout << benzer::findCommonSymbols(common, input, second) << '\n';
  std::cout << benzer::hasRepeatingSymbols(input) << '\n';

  std::free(common);
  std::free(input);
  return 0;
}
