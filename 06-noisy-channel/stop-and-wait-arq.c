#include <stdbool.h>
#include <stdio.h>

int main(void)
{
    int total_frames;
    int current_frame = 1;
    int choice;
    bool is_retransmission = false;

    printf("===================================================\n");
    printf(" INTERACTIVE STOP-AND-WAIT ARQ PROTOCOL (NOISY)\n");
    printf("===================================================\n\n");

    printf("Enter total number of frames to send: ");
    if (scanf("%d", &total_frames) != 1 || total_frames <= 0) {
        printf("Invalid input. Please enter a positive integer.\n");
        return 1;
    }

    printf("\n--- START TRANSMISSION ---\n\n");

    while (current_frame <= total_frames) {
        printf("[SENDER]: Frame %d sent to Receiver.\n", current_frame);

        if (is_retransmission) {
            printf("[RECEIVER]: Duplicate Frame %d detected! "
                   "Discarded/dismantled duplicate packet.\n",
                   current_frame);
        }

        printf("\nSelect Channel Status for Frame %d:\n", current_frame);
        printf(" 1. Successful Transmission (Frame & ACK delivered)\n");
        printf(" 2. Frame Lost in Channel (Timeout & Retransmit)\n");
        printf(" 3. ACK Lost in Channel (Timeout & Retransmit)\n");
        printf("Enter your choice (1-3): ");
        scanf("%d", &choice);
        printf("\n");

        switch (choice) {
        case 1:
            printf("[RECEIVER]: Sending ACK %d (Expecting Frame %d next)\n\n",
                   current_frame + 1, current_frame + 1);
            current_frame++;
            is_retransmission = false;
            break;

        case 2:
            printf("[CHANNEL]: *** ERROR: Frame %d LOST in transmission! ***\n",
                   current_frame);
            printf("[SENDER]: Timeout! Retransmitting Frame %d...\n\n",
                   current_frame);
            is_retransmission = false;
            break;

        case 3:
            printf("[RECEIVER]: Sending ACK %d (Expecting Frame %d next)\n",
                   current_frame + 1, current_frame + 1);
            printf("[CHANNEL]: *** ERROR: ACK %d LOST in transmission! ***\n",
                   current_frame + 1);
            printf("[SENDER]: Timeout! Retransmitting Frame %d...\n\n",
                   current_frame);
            is_retransmission = true;
            break;

        default:
            printf("[SYSTEM]: Invalid choice! Please select 1, 2, or 3.\n\n");
            break;
        }
    }

    printf("---------------------------------------------------\n");
    printf("[STATUS] All %d frames delivered and acknowledged successfully "
           "via Stop-and-Wait ARQ!\n",
           total_frames);
    printf("===================================================\n");
    return 0;
}
