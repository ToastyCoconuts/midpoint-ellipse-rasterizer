/*
 *used psuedocode from Computer Graphics: Principles and Practice 2nd Edition
 *page 90, Fig.3.21 Psuedocode for midpoint ellipse scan-conversion algorithm
 */
#include <iostream>
#include "BMP.h"
#include <cmath>

void midpoint_ellipse(BMP &bmp, double a, double b, int cx, int cy, uint8_t B, uint8_t G, uint8_t R, uint8_t A) {
    int x = 0; //x starting coordinate
    int y = b; //y starting coordinate(b is the distance from the center to the highest point)
    double a2 = a * a;
    double b2 = b * b;

    double d1 = b2 - a2 * b + a2 / 4; //decision parameter which determines which direction the next pixel is placed
    double dx = 2 * b2 * x;//change in x coordinate used to update decision parameter
    double dy = 2 * a2 * y;//change in y coordinate used to update decision parameter

    //initial points of ellipse, where x>=0(only right side)
    bmp.set_pixel(cx + x, cy + y, B, G, R, A);
    bmp.set_pixel(cx + x, cy - y, B, G, R, A);

    //region 1, d1 determines whether points move in both x and y direction
    while (dx < dy) {
        x++; //incrementing x to update d1
        dx += 2 * b2;
        if (d1 < 0) {//if d1 is negative, it is updated(quadrant 4)
            d1 += dx + b2; 
        } else {//if d1>=0 y is decremented and d1 is updated(quadrant 1)
            y--;
            dy -= 2 * a2;
            d1 += dx - dy + b2;
        }
        //plotting region 1 pixels symmetrical(quad 1 and 4)
        bmp.set_pixel(cx + x, cy + y, B, G, R, A);
        bmp.set_pixel(cx + x, cy - y, B, G, R, A);
    }

    //region 2, determines plotting approaching x axis
    double d2 = b2 * (x + 0.5) * (x + 0.5) + a2 * (y - 1) * (y - 1) - a2 * b2;

    while (y > 0) {
        y--;//decrementing y to update d2
        dy -= 2 * a2;
        if (d2 > 0){ //if d2 is positive, d2 updated with new y
            d2 += a2 - dy;
        } else {//if d2 not positive, d2 is updated with new x and y
            x++;
            dx += 2 * b2;
            d2 += dx - dy + a2;
        }
        //plotting region 2 pixels symmetrically(quad 1 and 4)
        bmp.set_pixel(cx + x, cy + y, B, G, R, A);
        bmp.set_pixel(cx + x, cy - y, B, G, R, A);
    }
}

int main() {

    //updated larger canvas
    BMP bmpNew(1500, 1500, false);
    bmpNew.fill_region(0, 0, 1500, 1500, 0, 0, 0, 0);

    double a = 16.0; //ellipse x parameter
    double b = 8.0; //ellipse y parameter

    int cx = a * 45; //center-point of ellipse along x axis
    int cy = 1500/2; //center-point of ellipse on y axis which is half of canvas height

    // Draw the solid outline of the ellipse
    midpoint_ellipse(bmpNew, a * 45, b * 45, cx, cy, 255, 255, 255, 0);

    bmpNew.write("output.bmp");
    return 0;
}
