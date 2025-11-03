#include "kernel/types.h"
#include "user/user.h"

int
main(int argc, char **argv)
{
  int pid;

  if(argc < 2){
    printf("usage: strace program [args...]\n");
    exit(1);
  }

  pid = fork();
  if(pid < 0){
    printf("strace: fork failed\n");
    exit(1);
  }

  if(pid == 0){
    // Child: exec the target program with the provided args.
    exec(argv[1], &argv[1]);
    // If exec returns, it failed.
    printf("strace: exec %s failed\n", argv[1]);
    exit(1);
  } else {
    // Parent: enable tracing for the child, then wait for it.
    if(trace() < 0){
      printf("strace: trace failed for pid %d\n", pid);
      // still wait for child to avoid orphaning
    }
    wait(0);
    exit(0);
  }
}
