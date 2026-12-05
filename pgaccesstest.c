#include "types.h"
#include "stat.h"
#include "user.h"

#define PGSIZE 4096

int
countbits(uint mask)
{
  int i, count = 0;

  for(i = 0; i < 32; i++){
    if(mask & (1U << i))
      count++;
  }

  return count;
}

int
main(void)
{
  char *memory;
  volatile char *base;
  uint mask;
  int i, j, rc;

  memory = sbrk(33 * PGSIZE);

  if(memory == (char*)-1){
    printf(1, "Allocation failed\n");
    exit();
  }

  base = (volatile char*)
         (((uint)memory + PGSIZE - 1)
         & ~(PGSIZE - 1));

  printf(1, "PGACCESS REQUIRED TESTS\n");

  // Test 1
  pgaccess((void*)base, 8, &mask);

  (void)base[0];
  base[3 * PGSIZE] = 1;
  base[7 * PGSIZE] = 1;

  pgaccess((void*)base, 8, &mask);
  printf(1, "Test 1: 0x%x\n", mask);

  // Test 2
  pgaccess((void*)base, 8, &mask);
  printf(1, "Test 2: 0x%x\n", mask);

  // Test 3
  base[3 * PGSIZE] = 1;
  pgaccess((void*)base, 8, &mask);
  printf(1, "Test 3: 0x%x\n", mask);

  // Test 4
  pgaccess((void*)base, 32, &mask);
  base[31 * PGSIZE] = 1;
  pgaccess((void*)base, 32, &mask);
  printf(1, "Test 4: 0x%x\n", mask);

  // Invalid arguments
  rc = pgaccess((void*)(base + 1), 8, &mask);
  printf(1, "Unaligned base: %d\n", rc);

  rc = pgaccess((void*)base, 0, &mask);
  printf(1, "Count 0: %d\n", rc);

  rc = pgaccess((void*)base, 33, &mask);
  printf(1, "Count 33: %d\n", rc);

  rc = pgaccess((void*)base, 8,
                (uint*)0xFFFFFFFF);
  printf(1, "Invalid pointer: %d\n", rc);

  // Failed call followed by retry
  pgaccess((void*)base, 8, &mask);
  base[3 * PGSIZE] = 1;

  rc = pgaccess((void*)base, 8,
                (uint*)0xFFFFFFFF);
  printf(1, "Failed call: %d\n", rc);

  pgaccess((void*)base, 8, &mask);
  printf(1, "Retry: 0x%x\n", mask);

  // Concentrated workload
  printf(1, "\nCONCENTRATED ACCESS\n");
  pgaccess((void*)base, 16, &mask);

  for(i = 1; i <= 10; i++){
    for(j = 0; j < 16; j++)
      base[(j % 2) * PGSIZE] = j;

    pgaccess((void*)base, 16, &mask);
    printf(1, "Interval %d: %d pages\n",
           i, countbits(mask));
  }

  // Spread-out workload
  printf(1, "\nSPREAD-OUT ACCESS\n");
  pgaccess((void*)base, 16, &mask);

  for(i = 1; i <= 10; i++){
    for(j = 0; j < 16; j++)
      base[j * PGSIZE] = j;

    pgaccess((void*)base, 16, &mask);
    printf(1, "Interval %d: %d pages\n",
           i, countbits(mask));
  }

  exit();
}
