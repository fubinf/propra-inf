#include <stdio.h>

int main(void) {
  int a = 42;
  int b = 7;
  double d = 1.5;
  int *p = &a;

  printf("a: Wert %d, Adresse %p\n", a, (void *)&a);
  printf("b: Wert %d, Adresse %p\n", b, (void *)&b);
  printf("d: Wert %f, Adresse %p\n", d, (void *)&d);
  printf("p: Wert %p, zeigt auf %d, Adresse von p %p\n", (void *)p, *p,
         (void *)&p);
  printf("sizeof p: %zu\n", sizeof p);

  *p = 43;
  printf("a = %d\n", a);

  p = &b;
  *p = 8;
  printf("a = %d, b = %d\n", a, b);

  return 0;
}
