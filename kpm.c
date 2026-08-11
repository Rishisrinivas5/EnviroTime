
// kpm.c

#include "types.h"
#include "defines.h"
#include "kpm_defines.h"
#include "delay.h"

#include <LPC21xx.h>

#include "lcd.h"
#include "lcd_defines.h"


/*==========================================================
                    KEYPAD LOOKUP TABLE
==========================================================*/

/*
 * This is a 4 x 4 matrix keypad.
 *
 * The row and column position of a pressed key is used
 * as an index into this table.
 *
 *              COLUMN
 *          0    1    2    3
 *
 * ROW 0    1    2    3    4
 * ROW 1    5    6    7    8
 * ROW 2    9    0    *    =
 * ROW 3    A    B    C    D
 *
 * Example:
 *
 *      r = 0, c = 0  -> '1'
 *      r = 1, c = 2  -> '7'
 *      r = 2, c = 1  -> '0'
 *      r = 3, c = 3  -> 'D'
 */


/*
 * ASCII characters are returned directly by KeyScan().
 */
u8 kpmLUT[4][4] =
{
    {'1', '2', '3', '4'},
    {'5', '6', '7', '8'},
    {'9', '0', '*', '='},
    {'A', 'B', 'C', 'D'}
};


/*==========================================================
                    KEYPAD INITIALIZATION
==========================================================*/

/*
 * Function:
 *      InitKPM()
 *
 * Purpose:
 *      Initializes keypad row pins.
 *
 * Matrix keypad operation:
 *
 *      Rows    -> Output
 *      Columns -> Input
 */
void InitKPM(void)
{
    /*
     * Configure all 4 row lines as outputs.
     *
     * WRITENIBBLE() writes a 4-bit value.
     *
     * ROW0 is the starting bit position of the row pins.
     *
     * 15 = 1111
     *
     * Therefore all four row pins are configured as
     * outputs.
     */


    /*
     * The column pins are kept as inputs.
     *
     * The controller checks the column input to determine
     * whether a key has been pressed.
     */
    WRITENIBBLE(IODIR1, ROW0, 15);
}


/*==========================================================
                    COLUMN SCAN
==========================================================*/

/*
 * Function:
 *      ColScan()
 *
 * Purpose:
 *      Checks whether ANY key is currently pressed.
 *
 * Return value:
 *
 *      0 -> some key is pressed
 *      1 -> no key is pressed
 */
u8 ColScan(void)
{
    u8 t;


    /*
     * Read all four column inputs.
     *
     * READNIBBLE() returns the 4-bit value.
     *
     * If the value is less than 15 (1111),
     * at least one column has become LOW.
     *
     * Therefore a key is pressed.
     */
    t = (READNIBBLE(IOPIN1, COL0) < 15) ? 0 : 1;


    /*
     * Return:
     *
     *      0 -> key pressed
     *      1 -> no key pressed
     */
    return t;
}


/*==========================================================
                    ROW CHECK
==========================================================*/

/*
 * Function:
 *      RowCheck()
 *
 * Purpose:
 *      Determines WHICH ROW contains the pressed key.
 *
 * Method:
 *
 *      Ground one row at a time.
 *      After grounding each row, check the columns.
 *
 * If a column becomes LOW, the pressed key belongs
 * to the currently grounded row.
 */
u8 RowCheck(void)
{
    u8 r;


    /*
     * Test all four rows.
     */
    for(r = 0; r < 4; r++)
    {

        /*
         * Ground one row at a time.
         *
         * ~(1 << r)
         *
         * creates a value where the selected row is LOW
         * and the other rows remain HIGH.
         *
         * Example:
         *
         * r = 0
         *
         * 1 << 0 = 0001
         *
         * ~(0001) -> ...1110
         *
         * Therefore row 0 becomes LOW.
         */
        WRITENIBBLE(IOPIN1, ROW0, ~(1 << r));


        /*
         * Check whether any column is LOW.
         *
         * If a key is present in this row,
         * ColScan() returns 0.
         *
         * !0 = 1
         *
         * Therefore the loop breaks.
         */
        if(!ColScan())
            break;
    }


    /*
     * Re-initialize all rows to LOW.
     */
    WRITENIBBLE(IOPIN1, ROW0, 0);


    /*
     * Return the detected row number.
     *
     * Possible values:
     *
     *      0, 1, 2, 3
     */
    return r;
}


/*==========================================================
                    COLUMN CHECK
==========================================================*/

/*
 * Function:
 *      ColCheck()
 *
 * Purpose:
 *      Determines WHICH COLUMN contains the pressed key.
 *
 * It checks each column individually.
 */
u8 ColCheck(void)
{
    u8 c;


    /*
     * Check all four columns.
     */
    for(c = 0; c < 4; c++)
    {

        /*
         * A LOW column indicates the pressed key.
         *
         * 0 -> key detected in this column.
         */
        if(READBIT(IOPIN1, COL0 + c) == 0)
            break;
    }


    /*
     * Return detected column number.
     *
     * Possible values:
     *
     *      0, 1, 2, 3
     */
    return c;
}


/*==========================================================
                    KEY SCAN
==========================================================*/

/*
 * Function:
 *      KeyScan()
 *
 * Purpose:
 *      Detects and identifies a single key press.
 *
 * Complete operation:
 *
 *      1. Wait for key press
 *      2. Detect row
 *      3. Detect column
 *      4. Use row/column in LUT
 *      5. Return actual key
 */
u8 KeyScan(void)
{
    u8 r, c, keyV;


    /*
     * Small delay for switch debouncing.
     *
     * Mechanical switches can generate multiple rapid
     * transitions when pressed.
     */
    delay_ms(200);


    /*------------------------------------------------------
                    WAIT FOR KEY PRESS
    ------------------------------------------------------*/

    /*
     * ColScan():
     *
     *      1 -> no key
     *      0 -> key pressed
     *
     * while(ColScan());
     *
     * keeps waiting while no key is detected.
     *
     * When a key is pressed:
     *
     * ColScan() = 0
     *
     * while(0) ends.
     */
    while(ColScan());


    /*------------------------------------------------------
                    IDENTIFY ROW
    ------------------------------------------------------*/

    /*
     * Determine the row where the key is located.
     */
    r = RowCheck();


    /*------------------------------------------------------
                    IDENTIFY COLUMN
    ------------------------------------------------------*/

    /*
     * Determine the column where the key is located.
     */
    c = ColCheck();


    /*------------------------------------------------------
                    GET KEY VALUE
    ------------------------------------------------------*/

    /*
     * Use row and column as indices into keypad LUT.
     *
     * Example:
     *
     *      r = 1
     *      c = 2
     *
     *      kpmLUT[1][2] = '7'
     */
    keyV = kpmLUT[r][c];


    /*
     * Delay to debounce/release the key.
     */
    delay_ms(200);


    /*
     * Return actual key character.
     */
    return keyV;
}


/*==========================================================
                    NUMERIC INPUT
==========================================================*/

/*
 * Function:
 *      ReadNum()
 *
 * Purpose:
 *      Reads a multi-digit number from keypad.
 *
 * Digits are entered one by one.
 *
 * Example:
 *
 *      Press 1
 *      Press 2
 *      Press 3
 *      Press =
 *
 * Result:
 *
 *      123
 */
u32 ReadNum(void)
{
    /*
     * keyV -> key returned by KeyScan()
     * sum  -> final numeric value
     */
    u32 keyV, sum = 0;


    /*
     * Keep accepting keys until '=' is pressed.
     */
    while(1)
    {

        /*
         * Wait for a keypad key.
         */
        keyV = KeyScan();


        /*--------------------------------------------------
                        DIGIT PRESSED
        --------------------------------------------------*/

        /*
         * Check whether key is between '0' and '9'.
         */
        if((keyV >= '0') && (keyV <= '9'))
        {

            /*
             * Add the newly entered digit.
             *
             * Formula:
             *
             *      sum = sum * 10 + digit
             *
             * Example:
             *
             * Enter 1:
             *      sum = 0*10 + 1 = 1
             *
             * Enter 2:
             *      sum = 1*10 + 2 = 12
             *
             * Enter 3:
             *      sum = 12*10 + 3 = 123
             */
            sum = (sum * 10) + (keyV - '0');


            /*
             * Move LCD cursor to second line.
             */
            CmdLCD(GOTO_LINE2_POS0);


            /*
             * Display the number entered so far.
             */
            U32LCD(sum);


            /*
             * Wait until the currently pressed key is released.
             */
            while(ColScan() == 0);
        }


        /*--------------------------------------------------
                        NON-DIGIT KEY
        --------------------------------------------------*/

        else
        {

            /*
             * '=' is treated as the ENTER/END key.
             */
            if(keyV == '=')
            {
                /*
                 * Clear LCD when input is completed.
                 */
                CmdLCD(CLEAR_LCD);
            }


            /*
             * Wait until key is released.
             */
            while(ColScan() == 0);


            /*
             * Exit input loop.
             */
            break;
        }
    }


    /*
     * Return the complete number entered.
     */
    return sum;
}


/*==========================================================
                NUMERIC INPUT WITH PASSWORD MASKING
==========================================================*/

/*
 * Function:
 *      ReadNum1()
 *
 * Purpose:
 *      Reads a number from keypad and displays '*'
 *      instead of the actual digits.
 *
 * This function is used by enter_password() in your
 * password file.
 *
 * Example:
 *
 *      User enters:
 *
 *          1111
 *
 * LCD displays:
 *
 *          ****
 *
 * But the function returns:
 *
 *          1111
 */
u32 ReadNum1(void)
{
    /*
     * keyV -> keypad key
     * sum  -> actual numeric value
     * c    -> number of digits entered
     * i    -> loop counter
     */
    u32 keyV, sum = 0, c = 0, i;


    /*
     * Continue reading until '=' is pressed.
     */
    while(1)
    {

        /*
         * Read one keypad key.
         */
        keyV = KeyScan();


        /*--------------------------------------------------
                        DIGIT PRESSED
        --------------------------------------------------*/

        /*
         * Check whether the key is a number.
         */
        if((keyV >= '0') && (keyV <= '9'))
        {

            /*
             * Increase digit count.
             */
            c++;


            /*
             * Build the actual password number.
             *
             * Example:
             *
             * 1 -> sum = 1
             * 1 -> sum = 11
             * 1 -> sum = 111
             * 1 -> sum = 1111
             */
            sum = (sum * 10) + (keyV - '0');


            /*
             * Move to second LCD line.
             */
            CmdLCD(GOTO_LINE2_POS0);


            /*
             * Display '*' for every digit entered.
             *
             * The actual password is NOT displayed.
             */
            for(i = 0; i < c; i++)
            {
                CharLCD('*');
            }


            /*
             * Wait until the key is released.
             */
            while(ColScan() == 0);
        }


        /*--------------------------------------------------
                    ENTER / END INPUT
        --------------------------------------------------*/

        else
        {

            /*
             * '=' is used as the ENTER key.
             */
            if(keyV == '=')
            {
                /*
                 * Clear LCD after password entry.
                 */
                CmdLCD(CLEAR_LCD);
            }


            /*
             * Wait for key release.
             */
            while(ColScan() == 0);


            /*
             * Finish reading the password.
             */
            break;
        }
    }


    /*
     * Return the actual numeric password.
     *
     * Note:
     * The LCD only showed '*', but the actual number
     * is stored in sum.
     */
    return sum;

}
