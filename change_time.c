
#include "lcd.h"
#include "lcd_defines.h"
#include "types.h"
#include "adc.h"
#include "kpm.h"
#include "delay.h"
#include "myheader.h"


/*==========================================================
                    EXTERNAL VARIABLES
==========================================================*/

/*
 * These RTC-related variables are actually defined in
 * main.c.
 *
 * 'extern' allows this file to access the same variables.
 */
extern s32 hour, min, sec, date, month, year, day;


/*
 * Stores the key selected from the RTC menu.
 */
int keyV1;


/*
 * ReadNum() is implemented in kpm.c.
 *
 * It reads a multi-digit number from the keypad.
 */
u32 ReadNum(void);


/*==========================================================
                    CHANGE TIME / DATE / DAY
==========================================================*/

/*
 * Function:
 *      change_time()
 *
 * Purpose:
 *      Displays the RTC settings menu and allows the user
 *      to modify:
 *
 *          1. Time
 *          2. Date
 *          3. Day
 *          4. Exit
 *
 * This function is called from main.c after the user
 * selects option '1' from the main menu.
 */
void change_time(void)
{

    /*------------------------------------------------------
                    DISPLAY RTC MENU
    ------------------------------------------------------*/

    /*
     * Clear the LCD before displaying the menu.
     */
    CmdLCD(CLEAR_LCD);


    /*
     * Display:
     *
     *      1.TIME   2.DATE
     *      3.DAY    4.EXIT
     *
     * The cursor-position commands are used to arrange
     * the options on the LCD.
     */
    StrLCD("1.TIME");

    CmdLCD(GOTO_LINE1_POS0 + 7);
    StrLCD("2.DATE");

    CmdLCD(GOTO_LINE2_POS0 + 0);
    StrLCD("3.DAY");

    CmdLCD(GOTO_LINE2_POS0 + 6);
    StrLCD("4.EXIT");


    /*------------------------------------------------------
                    READ MENU OPTION
    ------------------------------------------------------*/

    /*
     * Wait for the user to press a keypad key.
     *
     * Example:
     *
     *      User presses '1'
     *      keyV1 = '1'
     */
    keyV1 = KeyScan();


    /*
     * Clear menu from LCD.
     */
    CmdLCD(CLEAR_LCD);


    /*------------------------------------------------------
                    PROCESS MENU OPTION
    ------------------------------------------------------*/

    switch(keyV1)
    {

        /*==================================================
                        OPTION 1 - TIME
        ==================================================*/

        case '1':

            /*
             * Ask user to enter hour.
             *
             * Valid range:
             *
             *      00 - 23
             */
            StrLCD("ENTER H(00-23)");


            /*
             * Read hour using keypad.
             *
             * ReadNum() accepts multiple digits and ends
             * when '=' is pressed.
             */
            hour = ReadNum();


            /*
             * Clear LCD before asking for minutes.
             */
            CmdLCD(CLEAR_LCD);


            /*
             * Ask user to enter minutes.
             *
             * Valid range:
             *
             *      00 - 59
             */
            StrLCD("ENTER M(00-59)");


            /*
             * Read minute value.
             */
            min = ReadNum();


            /*
             * Reset seconds to zero whenever the user
             * changes the time.
             *
             * Example:
             *
             * User sets 14:30
             *
             * RTC becomes:
             *
             *      14:30:00
             */
            sec = 0;


            /*
             * Write the new time into the RTC registers.
             *
             *      HOUR = hour
             *      MIN  = min
             *      SEC  = sec
             */
            SetRTCTimeInfo(hour, min, sec);


            /*
             * Clear LCD after setting the time.
             */
            CmdLCD(CLEAR_LCD);

            break;


        /*==================================================
                        OPTION 2 - DATE
        ==================================================*/

        case '2':

            /*
             * Ask user to enter date/day of month.
             *
             * Expected range:
             *
             *      01 - 31
             */
            StrLCD("ENTER DT(01-31)");


            /*
             * Read date from keypad.
             */
            date = ReadNum();


            /*
             * Clear LCD before next input.
             */
            CmdLCD(CLEAR_LCD);


            /*
             * Ask user to enter month.
             *
             * Expected range:
             *
             *      01 - 12
             */
            StrLCD("ENTER MT (01-12)");


            /*
             * Read month.
             */
            month = ReadNum();


            /*
             * Clear LCD before asking for year.
             */
            CmdLCD(CLEAR_LCD);


            /*
             * Ask user to enter year.
             *
             * Example:
             *
             *      2026
             */
            StrLCD("ENTER YEAR");


            /*
             * Read year from keypad.
             */
            year = ReadNum();


            /*
             * Write the entered date into the RTC.
             *
             *      DOM   = date
             *      MONTH = month
             *      YEAR  = year
             */
            SetRTCDateInfo(date, month, year);


            /*
             * Clear LCD.
             */
            CmdLCD(CLEAR_LCD);

            break;


        /*==================================================
                        OPTION 3 - DAY
        ==================================================*/

        case '3':

            /*
             * Ask user to enter day-of-week number.
             *
             * Expected values:
             *
             *      0 -> SUN
             *      1 -> MON
             *      2 -> TUE
             *      3 -> WED
             *      4 -> THU
             *      5 -> FRI
             *      6 -> SAT
             */
            StrLCD("ENTER DAY(0-6)");


            /*
             * Read one key directly.
             *
             * KeyScan() returns an ASCII character.
             *
             * For example:
             *
             *      Press '3'
             *      day = '3'
             *
             * IMPORTANT:
             * This is different from ReadNum().
             */
            day = KeyScan();


            /*
             * Write the value into the RTC DOW register.
             */
            SetRTCDay(day);


            /*
             * Clear LCD.
             */
            CmdLCD(CLEAR_LCD);

            break;


        /*==================================================
                        OPTION 4 - EXIT
        ==================================================*/

        case '4':

            /*
             * Do nothing.
             *
             * break exits the switch and returns from
             * change_time().
             */
            break;


        /*==================================================
                    INVALID MENU OPTION
        ==================================================*/

        default:

            /*
             * Display error message if the user presses
             * a key other than 1, 2, 3 or 4.
             */
            StrLCD("INVALID CHOICE");


            /*
             * Wait before clearing the message.
             */
            delay_ms(2);


            /*
             * Clear LCD.
             */
            CmdLCD(CLEAR_LCD);

            break;
    }

} /* End of change_time() */
