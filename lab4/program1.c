#include "library.h"
#include "input.h"
int main(void)
{
    int cmd, a, b, status;
    while ((status = read_command(&cmd, &a, &b)) != 0) {
        if (status < 0 || cmd == 0) {
            puts("Invalid command");
        } else if (cmd == 1) {
            printf("%d\n", gcd(a, b));
        } else {
            printf("%.8f\n", e(a));
        }
    }
    return ferror(stdin) ? 1 : 0;
}
