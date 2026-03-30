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

void setPosition(uint8_t x, uint8_t y)
{
    vga.col = x;
    vga.row = y;
}

void clearScreen()
{
    for(int i = 0; i < VGA_HEIGHT; i++)
    {
        for(int j = 0; j < VGA_WIDTH; j++)
        {
            vga.buffer[i*VGA_WIDTH + j] = 0;
        }
    }
}

void scrollDown()
{
    for(int i = 0; i < VGA_WIDTH; i++)
        vga.buffer[i] = 0;

    for(int row = 1; row < VGA_HEIGHT; row++)
    {
        for(int column = 0; column < VGA_WIDTH; column++)
        {
            vga.buffer[(row-1) * VGA_WIDTH + column] = vga.buffer[row * VGA_WIDTH + column];
        }
    }

    for(int i = 0; i < VGA_WIDTH; i++)
        vga.buffer[24 * VGA_WIDTH + i] = 0;
}

void putChar(char c)
{

    if(vga.col >= VGA_WIDTH)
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

    if(vga.row >= VGA_HEIGHT)
    {
        scrollDown();
        vga.row = 24;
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
    putString("=== Debut ===\n");
    for(int i = 1; i < 75; i++)
    {
        for(int k =0; k < 10000000; k++);

        for(int j = 0; j < i; j++)
        {
            putChar('-');
        }
 
        putChar('\n');
    }
    putString("=== Fin ===\n");
    clearScreen();
}
