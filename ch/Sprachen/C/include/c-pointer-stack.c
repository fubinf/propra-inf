#include <stdio.h>

int *saved;

void descend(int depth) {
  int local = depth * 10;

  printf("Eintritt: depth=%d local=%d &local=%p\n", depth, local, (void *)&local);

  if (depth < 3) {
    descend(depth + 1);
  }

  printf("Austritt: depth=%d local=%d\n", depth, local);
}

void swapWrong(int a, int b) {
  int tmp = a;
  a = b;
  b = tmp;
}

void swapValues(int *a, int *b) {
  int tmp = *a;
  *a = *b;
  *b = tmp;
}

void remember(void) {
  int v = 42;
  saved = &v;
}

void other(void) {
  int w1 = 91;
  int w2 = 92;
  int w3 = 93;

  printf("%d %d %d\n", w1, w2, w3);
}

int main(void) {
  /* Teil 1 */
  descend(1);

  /* Teil 2: Kommentarzeichen entfernen
  int x = 1;
  int y = 2;
  printf("Ausgangszustand: x=%d y=%d\n", x, y);
  swapWrong(x, y);
  printf("Falsch: x=%d y=%d\n", x, y);
  swapValues(&x, &y);
  printf("Korrekt: x=%d y=%d\n", x, y);
  */

  /* Teil 3: Kommentarzeichen entfernen
  remember();
  printf("Vorher: %d\n", *saved);
  other();
  printf("Nachher: %d\n", *saved);
  */

  return 0;
}