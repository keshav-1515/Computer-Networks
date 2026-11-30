#include <stdio.h>

int main(void)
{
    int total_frames;
    int window_size;
    int base = 1;
    int next_send = 1;
    int expected_frame = 1;
    int choice;

    printf("=========================================================\n");
    printf(" INTERACTIVE GO-BACK-N ARQ PROTOCOL (NOISY CHANNEL)\n");
    printf("=========================================================\n\n");

    printf("Enter total number of frames to send: ");
    if (scanf("%d", &total_frames) != 1 || total_frames <= 0) {
        printf("Invalid input. Exiting.\n");
        return 1;
    }

    printf("Enter Window Size (N): ");
    if (scanf("%d", &window_size) != 1 || window_size <= 0) {
        printf("Invalid input. Exiting.\n");
        return 1;
    }

    printf("\n--- START TRANSMISSION ---\n\n");

    while (base <= total_frames) {
        int window_end = (base + window_size - 1 < total_frames)
                             ? base + window_size - 1
                             : total_frames;

        printf(">>> Current Window Status: Frames [%d to %d] <<<\n",
               base, window_end);

        while (next_send <= window_end) {
            printf("[SENDER]: Transmitting Frame %d\n", next_send);
            next_send++;
        }

        printf("\nSelect Channel Status for Frame %d (Base of current window):\n",
               base);
        printf(" 1. Successful Transmission (Frame & ACK delivered)\n");
        printf(" 2. Frame Lost in Channel (Triggers Go-Back-N Retransmission)\n");
        printf(" 3. ACK Lost in Channel (Triggers Go-Back-N Retransmission)\n");
        printf("Enter your choice (1-3): ");
        scanf("%d", &choice);
        printf("\n");

        switch (choice) {
        case 1:
            if (expected_frame == base) {
                expected_frame++;
                printf("[RECEIVER]: Frame %d received successfully.\n", base);
                printf("[RECEIVER]: Sending ACK %d (Expecting Frame %d next)\n",
                       base + 1, base + 1);
            } else {
                printf("[RECEIVER]: Duplicate/Repeated Frame %d detected!\n",
                       base);
                printf("[RECEIVER]: Discarded/dismantled previous duplicate "
                       "frame, took current frame.\n");
                printf("[RECEIVER]: Resending ACK %d (Expecting Frame %d next)\n",
                       expected_frame, expected_frame);
            }

            base++;
            printf("--> ACK received successfully! Window slid forward to "
                   "Frame %d.\n\n",
                   base);
            break;

        case 2:
            printf("[CHANNEL]: *** ERROR: Frame %d LOST in transmission! ***\n",
                   base);
            printf("[RECEIVER]: Expected Frame %d, discarded/dismantled "
                   "out-of-order frame(s)!\n",
                   base);
            printf("[SENDER]: Timeout waiting for ACK %d!\n", base + 1);
            printf("[SENDER]: *** GO-BACK-N TRIGGERED ***\n");
            printf("[SENDER]: Rolling back send pointer from Frame %d to "
                   "Frame %d...\n\n",
                   next_send - 1, base);
            next_send = base;
            break;

        case 3:
            if (expected_frame == base) {
                expected_frame++;
                printf("[RECEIVER]: Frame %d received successfully.\n", base);
                printf("[RECEIVER]: Sending ACK %d (Expecting Frame %d next)\n",
                       base + 1, base + 1);
            } else {
                printf("[RECEIVER]: Duplicate/Repeated Frame %d detected!\n",
                       base);
                printf("[RECEIVER]: Discarded/dismantled previous duplicate "
                       "frame, took current frame.\n");
                printf("[RECEIVER]: Resending ACK %d (Expecting Frame %d next)\n",
                       expected_frame, expected_frame);
            }

            printf("[CHANNEL]: *** ERROR: ACK %d LOST in transmission! ***\n",
                   base + 1);
            printf("[SENDER]: Timeout waiting for ACK %d!\n", base + 1);
            printf("[SENDER]: *** GO-BACK-N TRIGGERED ***\n");
            printf("[SENDER]: Rolling back send pointer from Frame %d to "
                   "Frame %d...\n\n",
                   next_send - 1, base);
            next_send = base;
            break;

        default:
            printf("[SYSTEM]: Invalid choice! Please select 1, 2, or 3.\n\n");
            break;
        }

        printf("-------------------------------------------------------------------\n\n");
    }

    printf("[STATUS] All %d frames delivered and acknowledged successfully "
           "via Go-Back-N ARQ!\n",
           total_frames);
    printf("=========================================================\n");
    return 0;
}
