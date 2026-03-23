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

uint8_t getIndex()
{
    uint8_t i = vga.row * VGA_WIDTH+ vga.col;
    return i;
}

void endline()
{
    vga.col = 0;
    vga.row++;
}

void putChar(char c)
{
    uint8_t index = getIndex();

    if(vga.col == VGA_WIDTH)
    {
        endline();
    }

    switch (c)
    {
        case '\n':
        {
            endline();
            break;
        }
        default:
        {
            vga.buffer[index] = vga.color << 8 | c;
            vga.col++;
            break;
        }
    }
}

void putString(char* str)
{
    int i = 0;
    char chr = str[0];

    while(chr != 0)
    {
        putChar(chr);
        chr = str[++i];
    }
}

void kernel_main()
{
    initializeVGA();
    setColor(0x0F);
    putString("Hello World\n");
    putString("Comment tu vas ?");
    // TODO : Ajouter Le défilement du texte
}
