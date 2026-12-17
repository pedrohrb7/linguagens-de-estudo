#include <stdio.h>

/* print Fahrenheit-Celsius table
 for fahr = 0, 20, ..., 300 */

// 16-bits int lie between -32768 and +32767
// A float number is typically a 32-bit quantity, with at least six
// significant digits and magnitude generally between about 10-38 and 1038

void main() {
  int fahr, celcius;
  int lower, upper, step;

  lower = -100;
  upper = 100;
  step = 10;

  fahr = lower;
  printf("fahr\t celcius\t upper\n");
  while (fahr <= upper) {
    celcius = 5 * (fahr - 32) / 9;
    printf("%d\t%d\t%d\n", fahr, celcius, upper);
    fahr = fahr + step;
  }
}
