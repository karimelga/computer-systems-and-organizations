#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>   // for chmod
#include <unistd.h>     // for truncate

#define BUFSIZE 4096


char buffer[BUFSIZE];

int main(void) {
    //get current user's computing ID
    char *me = getenv("USER");

    //build the path to my mailbox: /p/cso1/mailbox/<me>.chat
    snprintf(buffer, BUFSIZE, "/p/%s/mailbox/%s.chat", "cso1", me);
    char my_mailbox[BUFSIZE];
    strcpy(my_mailbox, buffer);  // save it; we'll need the path twice

    // try to open my mailbox for reading
    FILE *inbox = fopen(my_mailbox, "r");
    if (inbox == NULL) {
        // No file / can't read → assume no messages
        printf("You have no new messages\n");
    } else {
        // Read up to BUFSIZE-1 chars, null-terminate, print
        size_t got = fread(buffer, sizeof(char), BUFSIZE - 1, inbox);
        buffer[got] = '\0';

        if (got == 0) {
            printf("You have no new messages\n");
        } else {
            printf("Your messages:\n%s", buffer);
            if (buffer[got - 1] != '\n') {
                putchar('\n');
            }
        }

        fclose(inbox);

        // empty my mailbox file (truncate to size 0)
        if (truncate(my_mailbox, 0) != 0) {
            perror("truncate");
        }

        // Make sure others can read/write it
        if (chmod(my_mailbox, 0666) != 0) {
            perror("chmod (my mailbox)");
        }
    }

    //Ask who to message
    char recipient[BUFSIZE];
    printf("Who would you like to message?\n");

    if (fgets(recipient, sizeof(recipient), stdin) == NULL) {
        // input error or EOF
        return 0;
    }

    // Strip newline from recipient
    size_t len = strlen(recipient);
    if (len > 0 && recipient[len - 1] == '\n') {
        recipient[len - 1] = '\0';
        len--;
    }

    // If user just pressed Enter → exit without asking for message
    if (len == 0) {
        return 0;
    }

    //  Ask for the message
    char message[BUFSIZE];
    printf("What do you want to say?\n");

    if (fgets(message, sizeof(message), stdin) == NULL) {
        return 0;
    }

    // Strip newline from message
    len = strlen(message);
    if (len > 0 && message[len - 1] == '\n') {
        message[len - 1] = '\0';
    }

    // Build path to recipient's mailbox: /p/cso1/mailbox/<recipient>.chat
    snprintf(buffer, BUFSIZE, "/p/%s/mailbox/%s.chat", "cso1", recipient);
    char recipient_mailbox[BUFSIZE];
    strcpy(recipient_mailbox, buffer);

    //  Open recipient's mailbox in append mode (create if it doesn't exist)
    FILE *outbox = fopen(recipient_mailbox, "a");
    if (outbox == NULL) {
        perror("Could not open recipient mailbox");
        return 1;
    }

    //  Append "me: message\n"
    fprintf(outbox, "%s: %s\n", me, message);
    fclose(outbox);

    // Make sure others can read/write their mailbox too
    if (chmod(recipient_mailbox, 0666) != 0) {
        perror("chmod (recipient mailbox)");
    }

    return 0;
}
