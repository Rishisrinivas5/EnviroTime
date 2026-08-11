
// lcd.c

#include <LPC21xx.h>

#include "lcd_defines.h"
#include "defines.h"
#include "types.h"
#include "delay.h"


/*==========================================================
                    LOW LEVEL LCD FUNCTION
==========================================================*/

/*
 * Function:
 *      WriteLCD()
 *
 * Purpose:
 *      Sends one byte to the LCD.
 *
 * The byte can be either:
 *
 *      - a command
 *      - character/data
 *
 * depending on the state of LCD_RS.
 *
 * LCD_RW = 0 -> Write operation
 *
 * LCD_EN is used to generate the enable pulse required
 * by the LCD to latch the data.
 */
void WriteLCD(u8 byte)
{
    /*
     * Select WRITE operation.
     *
     * RW = 0 means write.
     */
    IOCLR0 = 1 << LCD_RW;


    /*
     * Put the 8-bit data on LCD data pins D0-D7.
     *
     * WRITEBYTE() is a macro/function defined in
     * defines.h.
     *
     * IOPIN0 -> GPIO port register
     * LCD_DATA -> starting position of LCD data pins
     * byte -> data to be written
     */
    WRITEBYTE(IOPIN0, LCD_DATA, byte);


    /*
     * Generate HIGH-to-LOW pulse on Enable pin.
     *
     * LCD latches the data during this enable pulse.
     */
    IOSET0 = 1 << LCD_EN;


    /*
     * Small delay to keep Enable HIGH.
     */
    delay_us(1);


    /*
     * Bring Enable LOW.
     *
     * HIGH -> LOW transition tells LCD to latch
     * the data.
     */
    IOCLR0 = 1 << LCD_EN;


    /*
     * Wait for LCD to complete the operation.
     */
    delay_ms(2);
}


/*==========================================================
                    LCD COMMAND FUNCTION
==========================================================*/

/*
 * Function:
 *      CmdLCD()
 *
 * Purpose:
 *      Sends a command/instruction to the LCD.
 *
 * Examples:
 *
 *      CLEAR_LCD
 *      cursor positioning
 *      display ON/OFF
 *      LCD mode selection
 */
void CmdLCD(u8 cmd)
{
    /*
     * RS = 0 selects the LCD command/instruction register.
     */
    IOCLR0 = 1 << LCD_RS;


    /*
     * Send the command to LCD.
     */
    WriteLCD(cmd);
}


/*==========================================================
                    LCD INITIALIZATION
==========================================================*/

/*
 * Function:
 *      InitLCD()
 *
 * Purpose:
 *      Initializes the LCD in:
 *
 *          8-bit mode
 *          2-line display
 *
 * It also configures the GPIO pins connected to LCD.
 */
void InitLCD(void)
{
    /*------------------------------------------------------
                CONFIGURE LCD DATA PINS
    ------------------------------------------------------*/

    /*
     * Configure LCD data pins D0-D7 as OUTPUT.
     *
     * 0xFF = 11111111
     */
    WRITEBYTE(IODIR0, LCD_DATA, 0xFF);


    /*
     * Configure LCD RS pin as output.
     */
    SETBIT(IODIR0, LCD_RS);


    /*
     * Configure LCD RW pin as output.
     */
    SETBIT(IODIR0, LCD_RW);


    /*
     * Configure LCD Enable pin as output.
     */
    SETBIT(IODIR0, LCD_EN);


    /*------------------------------------------------------
                    LCD POWER-ON DELAY
    ------------------------------------------------------*/

    /*
     * Wait for LCD power supply to stabilize.
     */
    delay_ms(15);


    /*------------------------------------------------------
                    LCD INITIALIZATION SEQUENCE
    ------------------------------------------------------*/

    /*
     * Send 0x30 three times as part of the LCD
     * initialization sequence.
     */
    CmdLCD(0x30);

    delay_ms(4);

    delay_us(100);

    CmdLCD(0x30);

    delay_us(100);

    CmdLCD(0x30);


    /*
     * Configure LCD:
     *
     *      8-bit interface
     *      2-line display
     */
    CmdLCD(MODE_8BIT_2LINE);


    /*
     * Turn display ON and cursor OFF.
     */
    CmdLCD(DSP_ON_CUR_OFF);


    /*
     * Clear LCD display.
     */
    CmdLCD(CLEAR_LCD);


    /*
     * Set cursor movement to right after
     * writing a character.
     */
    CmdLCD(SHIFT_CUR_RIGHT);
}


/*==========================================================
                    CHARACTER DISPLAY
==========================================================*/

/*
 * Function:
 *      CharLCD()
 *
 * Purpose:
 *      Displays one ASCII character on the LCD.
 *
 * Example:
 *
 *      CharLCD('A');
 *
 * displays:
 *
 *      A
 */
void CharLCD(u8 asciiVal)
{
    /*
     * RS = 1 selects the LCD data register.
     *
     * RS = 0 -> command
     * RS = 1 -> data/character
     */
    IOSET0 = 1 << LCD_RS;


    /*
     * Send the ASCII character to LCD.
     */
    WriteLCD(asciiVal);
}


/*==========================================================
                    STRING DISPLAY
==========================================================*/

/*
 * Function:
 *      StrLCD()
 *
 * Purpose:
 *      Displays a complete string on the LCD.
 *
 * Example:
 *
 *      StrLCD("HELLO");
 *
 * Internally:
 *
 *      H -> CharLCD()
 *      E -> CharLCD()
 *      L -> CharLCD()
 *      L -> CharLCD()
 *      O -> CharLCD()
 */
void StrLCD(s8 *s)
{
    /*
     * Continue until NULL character '\0'
     * is reached.
     */
    while(*s)
    {
        /*
         * Display current character.
         *
         * Then increment pointer to next character.
         */
        CharLCD(*s++);
    }
}


/*==========================================================
                    UNSIGNED INTEGER DISPLAY
==========================================================*/

/*
 * Function:
 *      U32LCD()
 *
 * Purpose:
 *      Displays an unsigned 32-bit integer on LCD.
 *
 * Example:
 *
 *      U32LCD(1234);
 *
 * Output:
 *
 *      1234
 */
void U32LCD(u32 n)
{
    /*
     * i is used as an index into the temporary array.
     */
    s32 i = 0;


    /*
     * Maximum 10 decimal digits for a 32-bit unsigned
     * integer.
     */
    u8 a[10];


    /*
     * Special case for zero.
     */
    if(n == 0)
    {
        CharLCD('0');
    }


    else
    {
        /*--------------------------------------------------
                    EXTRACT DIGITS
        --------------------------------------------------*/

        /*
         * Extract digits from right to left.
         *
         * Example:
         *
         * n = 1234
         *
         * n % 10 -> 4
         * n % 10 -> 3
         * n % 10 -> 2
         * n % 10 -> 1
         *
         * Therefore digits are initially stored as:
         *
         *      4 3 2 1
         */
        while(n > 0)
        {
            /*
             * Convert numeric digit to ASCII.
             *
             * '0' = 48
             */
            a[i++] = (n % 10) + 48;


            /*
             * Remove last digit.
             */
            n /= 10;
        }


        /*--------------------------------------------------
                    DISPLAY IN CORRECT ORDER
        --------------------------------------------------*/

        /*
         * Start from the last stored digit.
         *
         * This reverses the order:
         *
         *      4 3 2 1
         *
         * becomes:
         *
         *      1 2 3 4
         */
        for(--i; i >= 0; i--)
        {
            CharLCD(a[i]);
        }
    }
}


/*==========================================================
                    SIGNED INTEGER DISPLAY
==========================================================*/

/*
 * Function:
 *      S32LCD()
 *
 * Purpose:
 *      Displays a signed 32-bit integer.
 *
 * Example:
 *
 *      S32LCD(-25);
 *
 * Output:
 *
 *      -25
 */
void S32LCD(s32 n)
{
    /*
     * Check whether number is negative.
     */
    if(n < 0)
    {
        /*
         * Display minus sign.
         */
        CharLCD('-');


        /*
         * Convert negative number into positive
         * before sending it to U32LCD().
         */
        n = -n;
    }


    /*
     * Display the actual numeric value.
     */
    U32LCD(n);
}


/*==========================================================
                    FLOAT DISPLAY
==========================================================*/

/*
 * Function:
 *      F32LCD()
 *
 * Purpose:
 *      Displays a floating-point number with a
 *      specified number of decimal places.
 *
 * Parameters:
 *
 *      fn  -> floating-point number
 *      nDP -> number of decimal places
 *
 * Example:
 *
 *      F32LCD(25.75, 2);
 *
 * Output:
 *
 *      25.75
 */
void F32LCD(f32 fn, u8 nDP)
{
    /*
     * n -> integer part / temporary digit
     * i -> decimal digit counter
     */
    u32 n, i;


    /*
     * Check whether number is negative.
     */
    if(fn < 0.0)
    {
        /*
         * Display minus sign.
         */
        CharLCD('-');


        /*
         * Convert number to positive.
         */
        fn = -fn;
    }


    /*
     * Extract integer part.
     *
     * Example:
     *
     * fn = 25.75
     *
     * n = 25
     */
    n = fn;


    /*
     * Display integer part.
     */
    U32LCD(n);


    /*
     * Display decimal point.
     */
    CharLCD('.');


    /*
     * Generate required number of decimal digits.
     */
    for(i = 0; i < nDP; i++)
    {
        /*
         * Remove integer part.
         *
         * Example:
         *
         * 25.75 - 25 = 0.75
         */
        fn = (fn - n) * 10;


        /*
         * Extract next digit.
         *
         * 0.75 * 10 = 7.5
         * n = 7
         */
        n = fn;


        /*
         * Convert digit to ASCII and display it.
         */
        CharLCD(n + 48);
    }
}


/*==========================================================
                    CGRAM FUNCTION
==========================================================*/

/*
 * Function:
 *      BuildCGRAM()
 *
 * Purpose:
 *      Creates a custom character in the LCD's CGRAM.
 *
 * CGRAM = Character Generator RAM
 *
 * Parameters:
 *
 *      p       -> pointer to custom-character data
 *      nBytes  -> number of bytes to write
 */
void BuildCGRAM(u8 *p, u8 nBytes)
{
    /*
     * Loop counter.
     */
    u32 i;


    /*
     * Select CGRAM starting address.
     *
     * The following data bytes will be written
     * into CGRAM instead of normal DDRAM.
     */
    CmdLCD(GOTO_CGRAM_START);


    /*
     * Select write operation.
     */
    IOCLR0 = 1 << LCD_RW;


    /*
     * Select data register.
     */
    IOSET0 = 1 << LCD_RS;


    /*
     * Write each custom-character byte into CGRAM.
     */
    for(i = 0; i < nBytes; i++)
    {
        /*
         * Write custom-character data.
         */
        WriteLCD(p[i]);
    }


    /*
     * Return LCD cursor to DDRAM.
     *
     * DDRAM is the normal display memory.
     *
     * This moves cursor to line 2, position 13.
     */
    CmdLCD(GOTO_LINE2_POS0 + 13);
}
