#include <stdio.h>
#include <stdlib.h>

void create_init_file() {
    FILE* file = fopen("a", "r");
    if (file == NULL) {
        perror("Не удалось открыть файл\n");
        exit(-1);
    }

    if (fclose(file)) {
        perror("Не удалось закрыть файл\n");
        exit(-1);
    }
}
int main(void) {
    return 0;
}