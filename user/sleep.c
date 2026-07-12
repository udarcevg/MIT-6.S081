#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int
main(int argc, char *argv[])
{
  printf("LOG: Sleep program started successfully!\n");

  if(argc < 2){
    printf("LOG: Error - not enough arguments\n");
    exit(1);
  }

  int ticks = atoi(argv[1]);
  printf("LOG: Prepared to sleep for %d ticks\n", ticks);

  pause(ticks);

  printf("LOG: Woke up successfully!\n");
  exit(0);
}