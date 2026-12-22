
#include "chat.h"

void save_history(SharedHistory *history,
                  const char *sender,
                  const char *message)
{
    if (history == NULL || history == MAP_FAILED)
        return;

    // Lock shared history before modifying it
    sem_t *lock = sem_open(SEM_NAME, 0);

    if (lock == SEM_FAILED) {
        perror("sem_open failed");
        return;
    }

    sem_wait(lock);

    if (history->count < MAX_HISTORY) {

        int index = history->count;

        strncpy(history->messages[index].sender,
                sender, sizeof(history->messages[index].sender) - 1);

        strncpy(history->messages[index].message,
                message, MAX_MESSAGE - 1);

        history->messages[index].timestamp = time(NULL);

        history->count++;
    }

    sem_post(lock);
    sem_close(lock);
}

void display_history(SharedHistory *history)
{
    if (history == NULL || history == MAP_FAILED)
        return;

    sem_t *lock = sem_open(SEM_NAME, 0);

    if (lock == SEM_FAILED) {
        perror("sem_open failed");
        return;
    }

    sem_wait(lock);

    printf("\n========== CHAT HISTORY ==========\n");

    for (int i = 0; i < history->count; i++) {

        char time_buffer[30];

        struct tm *tm_info =
            localtime(&history->messages[i].timestamp);

        strftime(time_buffer, sizeof(time_buffer),
                 "%H:%M:%S", tm_info);

        printf("[%s] %s: %s\n",
               time_buffer,
               history->messages[i].sender,
               history->messages[i].message);
    }

    printf("==================================\n\n");

    sem_post(lock);
    sem_close(lock);
}
