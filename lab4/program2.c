#include "library.h"
#include "input.h"
#include <dlfcn.h>
typedef struct {
    void *handle;
    gcd_func *gcd_ptr;
    e_func *e_ptr;
} Library;
static int load_library(const char *path, Library *lib)
{
    void *handle = dlopen(path, RTLD_NOW | RTLD_LOCAL);
    if (!handle) { fprintf(stderr, "%s\n", dlerror()); return 0; }
    dlerror();
    gcd_func *g = (gcd_func *)dlsym(handle, "gcd");
    const char *error = dlerror();
    if (error || !g) { fprintf(stderr, "Cannot load gcd\n"); dlclose(handle); return 0; }
    e_func *f = (e_func *)dlsym(handle, "e");
    error = dlerror();
    if (error || !f) { fprintf(stderr, "Cannot load e\n"); dlclose(handle); return 0; }
    lib->handle = handle;
    lib->gcd_ptr = g;
    lib->e_ptr = f;
    return 1;
}
int main(void)
{
    const char *paths[] = {"./libmath1.so", "./libmath2.so"};
    int current = 0;
    Library lib;
    if (!load_library(paths[current], &lib)) { return 1; }
    int cmd, a, b, status;
    while ((status = read_command(&cmd, &a, &b)) != 0) {
        if (status < 0) { puts("Invalid command"); }
        else if (cmd == 0) {
            Library next;
            if (load_library(paths[1 - current], &next)) {
                if (dlclose(lib.handle) != 0) { fprintf(stderr, "%s\n", dlerror()); }
                lib = next;
                current = 1 - current;
                printf("Library %d\n", current + 1);
            }
        } else if (cmd == 1) { printf("%d\n", lib.gcd_ptr(a, b)); }
        else { printf("%.8f\n", lib.e_ptr(a)); }
    }
    int result = ferror(stdin) ? 1 : 0;
    if (dlclose(lib.handle) != 0) { fprintf(stderr, "%s\n", dlerror()); result = 1; }
    return result;
}
