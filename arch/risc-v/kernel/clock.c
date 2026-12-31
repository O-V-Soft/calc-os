#include <riscv.h>
#include <video.h>
#include <utils.h>
#include <coms.h>

void clock_main() {
    if (current_mode != 0) {
        draw_rect(965, 2, 55, 34, COLOR_LIGHT_GRAY); 
        draw_cube(993, 20, 110, 15, 15);

        x = 990; y = 20;
                
        lifetime();
    }
}
