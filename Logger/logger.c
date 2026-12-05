
#include <stdio.h>
#include <string.h>

#include "logger.h"

/* Add event to circular log */
void log_event(EventLog *log,
               const char *code,
               const char *message)
{
    DiagnosticEvent *event;

    if (log == NULL || code == NULL || message == NULL)
        return;

    event = &log->events[log->next_index];

    event->sequence = ++log->total;

    strncpy(event->code, code, sizeof(event->code) - 1);
    event->code[sizeof(event->code) - 1] = '\0';

    strncpy(event->message, message,
            sizeof(event->message) - 1);
    event->message[sizeof(event->message) - 1] = '\0';

    log->next_index = (log->next_index + 1) % LOG_CAPACITY;

    if (log->count < LOG_CAPACITY)
        log->count++;
}

/* Display event history in chronological order */
void display_event_log(const EventLog *log)
{
    unsigned int i;
    unsigned int start;

    if (log == NULL)
        return;

    printf("\n===== DIAGNOSTIC EVENT LOG =====\n");

    if (log->count == 0)
    {
        printf("No events recorded.\n");
        return;
    }

    start = (log->next_index + LOG_CAPACITY - log->count)
            % LOG_CAPACITY;

    for (i = 0; i < log->count; i++)
    {
        unsigned int index = (start + i) % LOG_CAPACITY;
        const DiagnosticEvent *event = &log->events[index];

        printf("[%u] %s : %s\n",
               event->sequence,
               event->code,
               event->message);
    }

    printf("Total events recorded: %u\n", log->total);
}

