
#include "chat.h"

typedef struct {
    mqd_t receive_queue;
} ReceiverArgs;

SharedHistory *history;
sem_t *history_lock;

/* =========================================
   RECEIVER THREAD
   ========================================= */

void *receive_messages(void *arg)
{
    ReceiverArgs *args = (ReceiverArgs *)arg;

    ChatMessage msg;
    unsigned int priority;

    while (1) {

        ssize_t bytes = mq_receive(
            args->receive_queue,
            (char *)&msg,
            sizeof(ChatMessage),
            &priority
        );

        if (bytes >= 0) {

            char time_buffer[30];

            struct tm *tm_info = localtime(&msg.timestamp);

            strftime(time_buffer, sizeof(time_buffer),
                     "%H:%M:%S", tm_info);

            printf("\n\n[%s] %s: %s",
                   time_buffer,
                   msg.sender,
                   msg.message);

            if (priority >= 10)
                printf(" [URGENT]");

            printf("\n> ");
            fflush(stdout);

        } else if (errno != EINTR) {

            perror("Message receiving failed");
            break;
        }
    }

    return NULL;
}

/* =========================================
   MAIN FUNCTION
   ========================================= */

int main(int argc, char *argv[])
{
    /* Validate user argument */

    if (argc != 2 ||
        (strcmp(argv[1], "A") != 0 &&
         strcmp(argv[1], "B") != 0)) {

        printf("Usage: %s A or B\n", argv[0]);
        return 1;
    }

    char *username = argv[1];

    printf("\n====================================\n");
    printf("       INTER-PROCESS CHAT\n");
    printf("====================================\n");

    printf("Welcome User %s!\n", username);

    /* STEP 1: Initialize semaphore */

    history_lock = sem_open(
        SEM_NAME,
        O_CREAT,
        0666,
        1
    );

    if (history_lock == SEM_FAILED) {
        perror("Semaphore initialization failed");
        return 1;
    }

    /* STEP 2: Initialize message queues */

    mqd_t queue_a, queue_b;

    if (initialize_queues(&queue_a, &queue_b) == -1) {

        sem_close(history_lock);
        return 1;
    }

    /* STEP 3: Initialize shared memory */

    int owner = initialize_shared_memory(&history);

    if (owner == -1) {

        mq_close(queue_a);
        mq_close(queue_b);
        sem_close(history_lock);

        return 1;
    }

    /* STEP 4: Register connected user */

    sem_wait(history_lock);

    history->active_users++;

    printf("Connected users: %d\n",
           history->active_users);

    sem_post(history_lock);

    /* STEP 5: Select queues */

    mqd_t receive_queue;
    mqd_t send_queue;

    if (strcmp(username, "A") == 0) {

        receive_queue = queue_a;
        send_queue = queue_b;

    } else {

        receive_queue = queue_b;
        send_queue = queue_a;
    }

    /* STEP 6: Start receiver thread */

    pthread_t receiver_thread;

    ReceiverArgs args;

    args.receive_queue = receive_queue;

    if (pthread_create(
            &receiver_thread,
            NULL,
            receive_messages,
            &args) != 0) {

        perror("Thread creation failed");

        sem_wait(history_lock);
        history->active_users--;
        sem_post(history_lock);

        mq_close(queue_a);
        mq_close(queue_b);

        cleanup_shared_memory(history, owner);
        sem_close(history_lock);

        return 1;
    }

    /* STEP 7: Display instructions */

    printf("\nChat connected successfully!\n");

    printf("------------------------------------\n");
    printf("Available Commands:\n");
    printf("------------------------------------\n");

    printf("Normal message : Type anything\n");
    printf("Urgent message : /urgent message\n");
    printf("Broadcast      : /all message\n");
    printf("Chat history   : /history\n");
    printf("Exit           : /exit\n");

    printf("------------------------------------\n\n");

    char input[MAX_MESSAGE];

    /* STEP 8: Message sending loop */

    while (1) {

        printf("> ");
        fflush(stdout);

        if (fgets(input, sizeof(input), stdin) == NULL)
            break;

        input[strcspn(input, "\n")] = '\0';

        if (strlen(input) == 0)
            continue;

        /* EXIT COMMAND */

        if (strcmp(input, "/exit") == 0) {

            printf("Leaving chat...\n");
            break;
        }

        /* HISTORY COMMAND */

        if (strcmp(input, "/history") == 0) {

            display_history(history);
            continue;
        }

        /* URGENT MESSAGE */

        if (strncmp(input, "/urgent ", 8) == 0) {

            char *message = input + 8;

            if (strlen(message) == 0)
                continue;

            send_message(
                send_queue,
                username,
                message,
                10
            );

            save_history(history, username, message);

            continue;
        }

        /* BROADCAST MESSAGE */

        if (strncmp(input, "/all ", 5) == 0) {

            char *message = input + 5;

            if (strlen(message) == 0)
                continue;

            send_message(
                queue_a,
                username,
                message,
                5
            );

            send_message(
                queue_b,
                username,
                message,
                5
            );

            save_history(history, username, message);

            continue;
        }

        /* NORMAL MESSAGE */

        send_message(
            send_queue,
            username,
            input,
            1
        );

        save_history(history, username, input);
    }

    /* STEP 9: CLEANUP */

    printf("\nDisconnecting User %s...\n", username);

    /* Stop receiver thread */

    pthread_cancel(receiver_thread);
    pthread_join(receiver_thread, NULL);

    /* Update active user count */

    sem_wait(history_lock);

    history->active_users--;

    int last_user = (history->active_users == 0);

    sem_post(history_lock);

    /* Close message queues */

    mq_close(queue_a);
    mq_close(queue_b);

    /* Unmap shared memory */

    cleanup_shared_memory(history, owner);

    sem_close(history_lock);

    /* Remove IPC resources if last user */

    if (last_user) {

        printf("Last user disconnected.\n");
        printf("Cleaning IPC resources...\n");

        mq_unlink(QUEUE_A);
        mq_unlink(QUEUE_B);

        shm_unlink(SHM_NAME);

        sem_unlink(SEM_NAME);

        printf("All IPC resources cleaned successfully!\n");
    }

    printf("User %s disconnected.\n", username);

    return 0;
}

