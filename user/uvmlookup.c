#include "kernel/types.h"
#include "user/user.h"

static int
parse_address(const char *s, uint64 *result)
{
  uint64 value = 0;
  int base = 10;
  int digit;

  if(s[0] == '0' && (s[1] == 'x' || s[1] == 'X')){
    base = 16;
    s += 2;
  }

  if(*s == '\0')
    return -1;

  while(*s){
    if(*s >= '0' && *s <= '9')
      digit = *s - '0';
    else if(*s >= 'a' && *s <= 'f')
      digit = *s - 'a' + 10;
    else if(*s >= 'A' && *s <= 'F')
      digit = *s - 'A' + 10;
    else
      return -1;

    if(digit >= base)
      return -1;

    if(value > (~(uint64)0 - digit) / base)
      return -1;

    value = value * base + digit;
    s++;
  }

  *result = value;
  return 0;
}

static void
print_hex(uint64 value)
{
  char digits[] = "0123456789abcdef";
  char buf[17];
  int i = 16;

  buf[i] = '\0';

  do {
    buf[--i] = digits[value & 15];
    value >>= 4;
  } while(value);

  printf("0x%s", &buf[i]);
}

int
main(int argc, char *argv[])
{
  uint64 va;

  if(argc != 2){
    printf("usage: uvmlookup <virtual_address>\n");
    exit(1);
  }

  if(parse_address(argv[1], &va) < 0){
    printf("invalid virtual address\n");
    exit(1);
  }

  printf("=== OUC uvmlookup ===\n");
  printf("query VA : ");
  print_hex(va);
  printf("\n");

  if(vmlookup(va) < 0)
    exit(1);

  exit(0);
}
