#include <stdio.h>
#include <sys/select.h>
#include <stdint.h>
#include <sys/time.h>
#include <raylib.h>
#include <unistd.h>
#include <fcntl.h>

// window resolution
#define WIDTH 800
#define HEIGHT 800

#define BUFSIZE 256

// sensitivity
#define SENSITIVITY 1.35f

typedef struct move {
    int x;
    int y;
} move_t;

move_t decode(int n, char* buf) {
    move_t move = { .x = 0, .y = 0 };

    // decode
    for (int i = 0; i + 2 < n; i += 3) {
        // move opcode ends by 0x08
        if (buf[i] & 0x08) {
            int8_t x_move = (int8_t)buf[i + 1];
            int8_t y_move = (int8_t)buf[i + 2];
            
            move.x += (int)(x_move * SENSITIVITY);
            move.y += (int)(y_move * SENSITIVITY);
        } else {
            printf("Not supported: %x\n", buf[i]);
        }
    }
    return move;
}

int main() {
    // const
    const Color bgcolor = { 0, 0, 0, 255 };            // background color
    const Color circle_color = { 255, 255, 255, 255 }; // circle pointer color
    const char* mouse_file = "/dev/input/mouse1";      // path to mouse (may not working on your computer, try another)

    char buf[BUFSIZE];  // buffer

    // open
    int fd = open(mouse_file, O_RDONLY | O_NONBLOCK);
    if (fd == -1) {
        printf("Error: Cannot open %s\n", mouse_file);
        return -1;
    }

    // init window
    InitWindow(WIDTH, HEIGHT, "Mouse Tracker");
        
    // init pos
    int x = WIDTH / 2;
    int y = HEIGHT / 2;

    // main loop
    while (!WindowShouldClose()) {
        // select init
        fd_set set;
        struct timeval tv;
        
        FD_ZERO(&set);
        FD_SET(fd, &set);
        
        tv.tv_sec = 0;
        tv.tv_usec = 0;
        
        int retval = select(fd + 1, &set, NULL, NULL, &tv);
        
        if (retval > 0 && FD_ISSET(fd, &set)) {
            int n = read(fd, buf, BUFSIZE);
            
            if (n > 0) {
                move_t move = decode(n, buf);
    
                // move
                x += move.x;
                y -= move.y;
                
                // clamp
                if (x < 0) x = 0;
                if (x >= WIDTH) x = WIDTH - 1;
                if (y < 0) y = 0;
                if (y >= HEIGHT) y = HEIGHT - 1;
            }
        }
        
        // drawing pointer and pos
        BeginDrawing();
            ClearBackground(bgcolor);
            DrawCircle(x, y, 10.0f, circle_color);
            DrawText(TextFormat("Mouse: %d, %d", x, y), 10, 10, 20, GREEN);
        EndDrawing();
    }
    
    // deinit
    close(fd);
    CloseWindow();
    return 0;
}
