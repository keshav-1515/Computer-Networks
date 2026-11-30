#include <stdio.h>

/* A frame carries only the identifier used by this educational simulation. */
struct Frame {
    int frame_id;
};

int main(void)
{
    int total_frames;
    struct Frame frame;

    printf("Enter total number of frames to send: ");
    if (scanf("%d", &total_frames) != 1 || total_frames <= 0) {
        printf("Invalid input. Please enter a positive integer.\n");
        return 1;
    }

    printf("\n--- Starting Data Transmission ---\n");

    for (int i = 1; i <= total_frames; i++) {
        frame.frame_id = i;
        printf("Sender: Frame %d sent.\n", frame.frame_id);
        printf("-----------------------------------\n");
    }

    printf("\nAll %d frames sent successfully!\n", total_frames);
    return 0;
}
