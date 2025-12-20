#include <milk/json.h>
#include <unistd.h>
#include <fcntl.h>
#include <milk/panic.h>

int main() {
    char buf[1024];
    int fd = open("test.json", O_RDONLY);
    if (fd == -1) panic("failed to open");
    int n = read(fd, buf, 1024);
    buf[n] = '\0';
    fprintf(stdout, "JSON: %s\n", buf);
    JSONblock json = parse(buf);
    printf("Lets\n");
    if (hm_str_JSONvalue_get(&json.values, "Roma") != NULL) {
        JSONvalue value = *hm_str_JSONvalue_get(&json.values, "Roma");
        printf("Roma: %d\n", value.value.integer);
    } else {
        printf("Не прошёл\n");
    }
}
