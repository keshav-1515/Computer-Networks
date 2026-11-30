#include <stdio.h>

struct Frame {
    int frame_no;
};

struct ACK {
    int ack_no;
};

int main(void)
{
    int total_frames;
    struct Frame sender_frame;
    struct ACK receiver_ack;

    printf("Enter total number of frames to send: ");
    if (scanf("%d", &total_frames) != 1 || total_frames <= 0) {
        printf("Invalid input. Please enter a positive integer.\n");
        return 1;
    }

    printf("\n--- Stop-and-Wait Data Transmission ---\n");

    for (int i = 1; i <= total_frames; i++) {
        sender_frame.frame_no = i;
        printf("sender frame %d sent to receiver\n", sender_frame.frame_no);

        receiver_ack.ack_no = sender_frame.frame_no + 1;
        printf("receiver %d sent to sender\n", receiver_ack.ack_no);
        printf("-----------------------------------\n");
    }

    printf("\nAll %d frames transmitted successfully!\n", total_frames);
    return 0;
}
