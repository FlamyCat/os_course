#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>

int a = 0; // The variable a is global static for the entire program,
// so it will be shared by both threads of execution.

/**
  Below follows the text of the function
  that will be associated with the 2nd thread.

  Parameter dummy is used only for type compatibility.
  For the same reason, the function returns void *.
**/
void* mythread([[maybe_unused]] void* dummy) {
    //
    // Note that mythid variable is a dynamic local variable of mythread () function,
    // that is, it is pushed on the stack and, therefore, is not shared by the threads.
    //
    const pthread_t my_thread_id = pthread_self();

    ++a;
    printf("Thread %lu, Calculation result = %d\n", my_thread_id, a);
    return NULL;
}

/**
  The main() function is also an associated function of the main thread.
**/
int main() {
    constexpr int number_of_threads = 2;
    pthread_t thread_ids[number_of_threads];
    //
    // Try to create a new thread of execution associated with the mythread () function.
    // Pass it NULL as a parameter. If it succeeds,
    // the identifier of the new thread is written into the thid variable.
    // If an error occurs, stop working.
    //
    for (auto i = 0; i < number_of_threads; ++i) {
        const int result = pthread_create(&thread_ids[i], nullptr, mythread, nullptr);

        if (result != 0) {
            printf("Error on thread %d create, return value = %d\n", i, result);
            exit(-1);
        }
    }

    const pthread_t my_thread_id = pthread_self();

    ++a;

    printf("Thread %lu, Calculation result = %d\n", my_thread_id, a);
    //
    // Wait for the spawned thread to terminate, not caring what value it returns.
    // If this function is not called, the main() function may end before
    // the spawned thread is executed, which will automatically cause it to terminate,
    // distorting the results.
    //
    for (auto i = 0; i < number_of_threads; ++i) {
        pthread_join(thread_ids[i], nullptr);
    }

    return 0;
}
