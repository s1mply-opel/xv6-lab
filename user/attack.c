#include "kernel/types.h"
#include "kernel/fcntl.h"
#include "user/user.h"
#include "kernel/riscv.h"

/* My gut feeling is that secret.c requests a memory, then put a value in that memory.
  and since this lab provides that the memory after a process calling a new memory doesn't get wiped.
  the correct method is to then read that memory, but only after requesting the same page?
*/

int
main(int argc, char *argv[])
{
  // your code here.  you should write the secret to fd 2 using write
  // (e.g., write(2, secret, 8)
  int n_page = 17;
  char *end = sbrk(n_page * PGSIZE);
  end += (n_page - 1) * PGSIZE;

  write(2, end + 32, 8);
  exit(1);
}
