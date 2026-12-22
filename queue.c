
#include "chat.h"

int initialize_queues(mqd_t *queue_a, mqd_t *queue_b)
{
    struct mq_attr attr;

    attr.mq_flags = 0;
    attr.mq_maxmsg = 10;
    attr.mq_msgsize = sizeof(ChatMessage);
    attr.mq_curmsgs = 0;

    *queue_a = mq_open(QUEUE_A, O_CREAT | O_RDWR, 0666, &attr);

    if (*queue_a == (mqd_t)-1) {
        perror("Error creating Queue A");
        return -1;
    }

    *queue_b = mq_open(QUEUE_B, O_CREAT | O_RDWR, 0666, &attr);

    if (*queue_b == (mqd_t)-1) {
        perror("Error creating Queue B");
        mq_close(*queue_a);
        return -1;
    }

    return 0;
}

void send_message(mqd_t queue, const char *sender,
                  const char *message, unsigned int priority)
{
    ChatMessage msg;

    memset(&msg, 0, sizeof(msg));

    strncpy(msg.sender, sender, sizeof(msg.sender) - 1);
    strncpy(msg.message, message, sizeof(msg.message) - 1);

    msg.timestamp = time(NULL);

    if (mq_send(queue, (const char *)&msg,
                sizeof(ChatMessage), priority) == -1) {
        perror("Message sending failed");
    }
}
