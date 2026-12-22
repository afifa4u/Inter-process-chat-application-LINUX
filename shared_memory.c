
#include "chat.h"

int initialize_shared_memory(SharedHistory **history)
{
    int fd;
    int owner = 0;

    // Try to create shared memory
    fd = shm_open(SHM_NAME, O_CREAT | O_EXCL | O_RDWR, 0666);

    if (fd >= 0) {
        owner = 1;

        // Set shared memory size
        if (ftruncate(fd, sizeof(SharedHistory)) == -1) {
            perror("ftruncate failed");
            close(fd);
            shm_unlink(SHM_NAME);
            return -1;
        }

    } else if (errno == EEXIST) {

        // Shared memory already exists
        fd = shm_open(SHM_NAME, O_RDWR, 0666);

        if (fd == -1) {
            perror("shm_open failed");
            return -1;
        }

    } else {
        perror("shm_open failed");
        return -1;
    }

    // Map shared memory into process address space
    *history = mmap(NULL,
                    sizeof(SharedHistory),
                    PROT_READ | PROT_WRITE,
                    MAP_SHARED,
                    fd,
                    0);

    close(fd);

    if (*history == MAP_FAILED) {
        perror("mmap failed");

        if (owner)
            shm_unlink(SHM_NAME);

        return -1;
    }

    // Initialize only when shared memory is newly created
    if (owner) {
        memset(*history, 0, sizeof(SharedHistory));
    }

    return owner;
}

void cleanup_shared_memory(SharedHistory *history, int owner)
{
    if (history != NULL && history != MAP_FAILED) {
        munmap(history, sizeof(SharedHistory));
    }

    // keep shared memory until both users have exited
    (void)owner;
}
