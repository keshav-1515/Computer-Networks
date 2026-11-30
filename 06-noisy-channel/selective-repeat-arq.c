#include <stdbool.h>
#include <stdio.h>

#define MAX_FRAMES 50

typedef struct {
    int frame_no;
    bool acked;
    bool buffered;
} FrameStatus;

int main(void)
{
    int total_frames;
    int window_size;
    FrameStatus frames[MAX_FRAMES];
    int base = 1;
    int choice;

    printf("===============================================================\n");
    printf(" INTERACTIVE SELECTIVE REPEAT ARQ PROTOCOL (NOISY CHANNEL)\n");
    printf("===============================================================\n\n");

    printf("Enter total number of frames to send: ");
    if (scanf("%d", &total_frames) != 1 || total_frames <= 0 ||
        total_frames >= MAX_FRAMES) {
        printf("Invalid input. Exiting.\n");
        return 1;
    }

    printf("Enter Window Size (N): ");
    if (scanf("%d", &window_size) != 1 || window_size <= 0) {
        printf("Invalid input. Exiting.\n");
        return 1;
    }

    for (int i = 1; i <= total_frames; i++) {
        frames[i].frame_no = i;
        frames[i].acked = false;
        frames[i].buffered = false;
    }

    printf("\n--- START TRANSMISSION ---\n\n");

    while (base <= total_frames) {
        printf(">>> Current Window: Frames [ ");
        for (int i = base; i < base + window_size && i <= total_frames; i++) {
            if (!frames[i].acked) {
                printf("%d ", i);
            }
        }
        printf("] <<<\n");

        for (int i = base; i < base + window_size && i <= total_frames; i++) {
            if (!frames[i].acked) {
                printf("[SENDER]   : Transmitting Frame %d\n", i);
            }
        }

        printf("\nEvaluate channel status for unacknowledged frames in the window:\n");

        for (int i = base; i < base + window_size && i <= total_frames; i++) {
            if (frames[i].acked) {
                continue;
            }

            printf("\nSelect Channel Status for Frame %d:\n", i);
            printf(" 1. Successful Transmission (Frame & ACK delivered)\n");
            printf(" 2. Frame Lost in Channel (Triggers Selective NAK/Timeout)\n");
            printf(" 3. ACK Lost in Channel (Triggers Selective Timeout)\n");
            printf("Enter choice (1-3): ");
            scanf("%d", &choice);
            printf("\n");

            switch (choice) {
            case 1:
                printf("[CHANNEL]  : Frame %d delivered successfully.\n", i);
                if (frames[i].buffered) {
                    printf("[RECEIVER] : Duplicate/Repeated Frame %d detected!\n",
                           i);
                    printf("[RECEIVER] : Discarded/dismantled previous duplicate "
                           "frame, took current frame.\n");
                    printf("[RECEIVER] : Resending ACK %d (Expecting Frame %d next)\n",
                           i + 1, i + 1);
                } else {
                    if (i == base) {
                        printf("[RECEIVER] : Received base Frame %d successfully.\n",
                               i);
                        printf("[RECEIVER] : Sending ACK %d (Expecting Frame %d next)\n",
                               i + 1, i + 1);
                    } else {
                        printf("[RECEIVER] : Out-of-order Frame %d received. "
                               "Buffered at Receiver.\n",
                               i);
                        printf("[RECEIVER] : Sending ACK %d (Expecting Frame %d next)\n",
                               i + 1, i + 1);
                    }
                    frames[i].buffered = true;
                }
                frames[i].acked = true;
                printf("[SENDER]   : ACK %d received successfully!\n", i + 1);
                break;

            case 2:
                printf("[CHANNEL]  : *** ERROR: Frame %d LOST in channel! ***\n",
                       i);
                printf("[RECEIVER] : Frame %d missing! Sending NAK %d / "
                       "Waiting for Timeout.\n",
                       i, i);
                printf("[SENDER]   : Target Frame %d marked for INDIVIDUAL "
                       "retransmission.\n",
                       i);
                break;

            case 3:
                printf("[CHANNEL]  : Frame %d delivered successfully.\n", i);
                if (frames[i].buffered) {
                    printf("[RECEIVER] : Duplicate/Repeated Frame %d detected!\n",
                           i);
                    printf("[RECEIVER] : Discarded/dismantled previous duplicate "
                           "frame, took current frame.\n");
                    printf("[RECEIVER] : Resending ACK %d (Expecting Frame %d next)\n",
                           i + 1, i + 1);
                } else {
                    printf("[RECEIVER] : Received Frame %d. Sending ACK %d "
                           "(Expecting Frame %d next)\n",
                           i, i + 1, i + 1);
                    frames[i].buffered = true;
                }
                printf("[CHANNEL]  : *** ERROR: ACK %d LOST in channel! ***\n",
                       i + 1);
                printf("[SENDER]   : Timeout waiting for ACK %d! Target Frame "
                       "%d marked for INDIVIDUAL retransmission.\n",
                       i + 1, i);
                break;

            default:
                printf("[SYSTEM]   : Invalid choice! Frame %d skipped for this round.\n",
                       i);
                break;
            }
        }

        int old_base = base;
        while (base <= total_frames && frames[base].acked) {
            base++;
        }

        if (base > old_base) {
            printf("\n--> Window Slid Forward! New Base Frame is %d.\n", base);
        } else {
            printf("\n--> Window Blocked! Base Frame %d still unacknowledged. "
                   "Only unacked frames will be retransmitted.\n",
                   base);
        }

        printf("-------------------------------------------------------------------\n\n");
    }

    printf("[STATUS] All %d frames delivered, buffered, and acknowledged "
           "successfully via Selective Repeat ARQ!\n",
           total_frames);
    return 0;
}
