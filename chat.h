
#ifndef CHAT_H
#define CHAT_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <mqueue.h>
#include <pthread.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <semaphore.h>
#include <time.h>
#include <errno.h>

#define QUEUE_A "/chat_queue_A"
#define QUEUE_B "/chat_queue_B"

#define SHM_NAME "/chat_shared_memory"
#define SEM_NAME "/chat_history_semaphore"

#define MAX_MESSAGE 256
#define MAX_HISTORY 100

typedef struct {
    char sender[20];
    char message[MAX_MESSAGE];
    time_t timestamp;
} ChatMessage;

typedef struct {
    int count;
    int active_users;
    ChatMessage messages[MAX_HISTORY];
} SharedHistory;

/* Message Queue Functions */
int initialize_queues(mqd_t *queue_a, mqd_t *queue_b);
void send_message(mqd_t queue, const char *sender,
                  const char *message, unsigned int priority);

/* Shared Memory Functions */
int initialize_shared_memory(SharedHistory **history);
void save_history(SharedHistory *history, const char *sender,
                  const char *message);
void display_history(SharedHistory *history);
void cleanup_shared_memory(SharedHistory *history, int owner);

/* Process Functions */
void *receive_messages(void *arg);

#endif
