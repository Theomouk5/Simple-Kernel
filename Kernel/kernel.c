#include <stdint.h>

#define VGA_BUFFER 0xB8000
#define VGA_HEIGHT 25
#define VGA_WIDTH 80

typedef struct
{
    uint8_t col;
    uint8_t row;
    uint8_t color;
    volatile uint16_t* buffer;
} Writer;

Writer vga;

void initializeVGA()
{
    vga.col = 0;
    vga.row = 0;
    vga.color = 0x0A;
    vga.buffer = (uint16_t*)VGA_BUFFER;
}

void setColor(uint8_t color)
{
    vga.color = color;
}

void putChar(char c)
{

    if(vga.col == VGA_WIDTH)
    {
        vga.row++;
        vga.col = 0;
    }

    switch (c)
    {
        case '\n':
            vga.row++;
            vga.col = 0;
            break;

        default:
            vga.buffer[vga.row * VGA_WIDTH + vga.col] = vga.color << 8 | c;
            vga.col++;
    }
}

void putString(char* str)
{
    int i = 0;
    while(str[i] != 0)
        putChar(str[i++]);
}

void kernel_main()
{
    initializeVGA();
    for(int i = 0; i < 10; i++)
        putString("Hello World\n");
}
