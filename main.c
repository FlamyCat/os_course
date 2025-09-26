#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>

int main() {
    int parent_to_child[2];
    int child_to_parent[2];

    size_t size;

    if (pipe(parent_to_child) < 0) {
        printf("Can't open parent->child pipe\n");
        exit(-1);
    }

    if (pipe(child_to_parent) < 0) {
        printf("Can't open child->parent pipe\n");
        exit(-1);
    }

    const int result = fork();

    if (result < 0) {
        printf("Can't fork child\n");
        exit(-1);
    }

    if (result > 0) {
        /* Parent process */

        size = write(parent_to_child[1], "Hello, child!\0", 14);

        if (size != 14) {
            printf("[PARENT] Can't write all string to pipe\n");
            exit(-1);
        }

        if (close(parent_to_child[1]) < 0) {
            printf("[PARENT] Can't close writing side of pipe\n");
            exit(-1);
        }

        char message_from_child[15];

        size = read(child_to_parent[0], message_from_child, 15);

        if (size < 0) {
            printf("Can't read the message from child\n");
            exit(-1);
        }

        printf("[PARENT] Message from child: \"%s\"\n", message_from_child);

        if (close(child_to_parent[0]) < 0) {
            printf("[PARENT] Can't close reading side of parent\n");
            exit(-1);
        }

        printf("[PARENT] Exit\n");
    } else {
        /* Child process */

        char message_from_parent[14];

        size = read(parent_to_child[0], message_from_parent, 14);

        if (size < 0) {
            printf("Can\'t read string from pipe\n");
            exit(-1);
        }

        printf("[CHILD] Message from parent: \"%s\"\n", message_from_parent);

        size = write(child_to_parent[1], "Hello, parent!\0", 15);

        if (size != 15) {
            printf("[CHILD] Can't write all string to pipe\n");
            exit(-1);
        }

        if (close(child_to_parent[0]) < 0) {
            printf("[CHILD] Can't close reading side of pipe\n");
            exit(-1);
        }

        if (close(parent_to_child[1]) < 0) {
            printf("[CHILD] Can't close writing side of pipe\n");
            exit(-1);
        }

        printf("[CHILD] Exit\n");
    }

    return 0;
}
