#include <ti/getcsc.h>
#include <ti/screen.h>
#include <ti/real.h>
#include <sys/timers.h>
#include <time.h>
#include <stdio.h>
#include <stdbool.h>

/* Default BPM (beats per minute) */
#define DEFAULT_BPM 120
#define MIN_BPM 40
#define MAX_BPM 200

/* Print BPM and current status on screen */
static void DisplayInterface(int bpm, bool running, float beat_progress)
{
    char bpm_str[20];
    char status_str[20];
    
    /* Clear screen */
    os_ClrHome();
    
    /* Display title */
    os_SetCursorPos(0, 0);
    os_PutStrFull("   TI-84 METRONOME");
    
    /* Display BPM */
    sprintf(bpm_str, "BPM: %d", bpm);
    os_SetCursorPos(1, 0);
    os_PutStrFull(bpm_str);
    
    /* Display status */
    sprintf(status_str, "Status: %s", running ? "PLAYING" : "STOPPED");
    os_SetCursorPos(2, 0);
    os_PutStrFull(status_str);
    
    /* Visual beat indicator - show large circle when beat occurs */
    if (running) {
        os_SetCursorPos(4, 0);
        if (beat_progress < 0.1f) {
            os_PutStrFull("        ●●●●●        ");
            os_SetCursorPos(5, 0);
            os_PutStrFull("      ●●●●●●●      ");
            os_SetCursorPos(6, 0);
            os_PutStrFull("        ●●●●●        ");
        } else {
            os_PutStrFull("         ○○○         ");
            os_SetCursorPos(5, 0);
            os_PutStrFull("        ○○○○○        ");
            os_SetCursorPos(6, 0);
            os_PutStrFull("         ○○○         ");
        }
    } else {
        os_SetCursorPos(4, 0);
        os_PutStrFull("         ---         ");
        os_SetCursorPos(5, 0);
        os_PutStrFull("      STOPPED       ");
        os_SetCursorPos(6, 0);
        os_PutStrFull("         ---         ");
    }
    
    /* Instructions */
    os_SetCursorPos(8, 0);
    os_PutStrFull("Controls:");
    os_SetCursorPos(9, 0);
    os_PutStrFull("ENTER: Start/Stop");
    os_SetCursorPos(10, 0);
    os_PutStrFull("UP/DOWN: Adjust BPM");
    os_SetCursorPos(11, 0);
    os_PutStrFull("CLEAR: Exit");
}

int main(void)
{
    int bpm = DEFAULT_BPM;
    bool running = false;
    clock_t last_beat = 0;
    clock_t start_time = 0;
    float beat_interval; /* in seconds */
    float beat_progress = 0.0f;
    
    /* Calculate initial beat interval */
    beat_interval = 60.0f / bpm;
    
    /* Initial display */
    DisplayInterface(bpm, running, beat_progress);
    
    while (true) {
        sk_key_t key = os_GetCSC();
        
        /* Handle key presses */
        if (key == sk_Enter) {
            /* Toggle start/stop */
            running = !running;
            if (running) {
                start_time = clock();
                last_beat = start_time;
            }
        } else if (key == sk_Up && bpm < MAX_BPM) {
            /* Increase BPM */
            bpm += 5;
            beat_interval = 60.0f / bpm;
        } else if (key == sk_Down && bpm > MIN_BPM) {
            /* Decrease BPM */
            bpm -= 5;
            beat_interval = 60.0f / bpm;
        } else if (key == sk_Clear) {
            /* Exit program */
            break;
        }
        
        /* Update beat timing if running */
        if (running) {
            clock_t current_time = clock();
            float elapsed_since_start = (float)(current_time - start_time) / CLOCKS_PER_SEC;
            float elapsed_since_beat = (float)(current_time - last_beat) / CLOCKS_PER_SEC;
            
            /* Calculate beat progress (0.0 to 1.0 within one beat cycle) */
            beat_progress = elapsed_since_beat / beat_interval;
            
            /* Check if it's time for the next beat */
            if (elapsed_since_beat >= beat_interval) {
                last_beat = current_time;
                beat_progress = 0.0f;
            }
        } else {
            beat_progress = 0.5f; /* Neutral position when stopped */
        }
        
        /* Update display */
        DisplayInterface(bpm, running, beat_progress);
        
        /* Small delay to prevent excessive CPU usage */
        /* Note: This is a simple delay loop, not ideal but works for demonstration */
        for (volatile int i = 0; i < 1000; i++) {
            /* Busy wait */
        }
    }
    
    /* Clear screen before exit */
    os_ClrHome();
    os_SetCursorPos(0, 0);
    os_PutStrFull("Metronome closed.");
    
    /* Wait for final key press */
    while (!os_GetCSC());
    
    return 0;
}