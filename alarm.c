
// alarm.c

#include "lcd.h"
#include "lcd_defines.h"
#include "types.h"
#include "adc.h"
#include "kpm.h"
#include "delay.h"


/*==========================================================
                    EXTERNAL VARIABLES
==========================================================*/

/*
 * These variables are defined in main.c:
 *
 *      s32 alarm_hour, alarm_min;
 *      u32 alarm_active, alarm_trigger;
 *
 * 'extern' allows this file to access the same variables.
 *
 * alarm_hour   -> stores alarm hour
 * alarm_min    -> stores alarm minute
 * alarm_trigger-> controls whether the alarm is allowed
 *                 to trigger
 */
extern s32 alarm_hour, alarm_min, alarm_trigger;


/*
 * Stores the option selected from the alarm menu.
 */
int keyV2;


/*
 * ReadNum() is implemented in kpm.c.
 *
 * It reads a multi-digit number from the keypad.
 */
u32 ReadNum(void);


/*==========================================================
                        ALARM MENU
==========================================================*/

/*
 * Function:
 *      alarm()
 *
 * Purpose:
 *      Provides the alarm settings menu.
 *
 * Menu:
 *
 *      1.SET A -> Set Alarm
 *      2.P-A   -> Previous Alarm
 *      3.EXIT  -> Exit menu
 *
 * IMPORTANT:
 *
 * This function does NOT continuously check the RTC.
 *
 * The actual alarm triggering is performed in main.c.
 */
void alarm(void)
{

    /*------------------------------------------------------
                    DISPLAY ALARM MENU
    ------------------------------------------------------*/

    /*
     * Display alarm menu:
     *
     *      1.SET A       2.P-A
     *      3.EXIT
     */
    StrLCD("1.SET A");


    /*
     * Move cursor to position 9 on line 1.
     */
    CmdLCD(GOTO_LINE1_POS0 + 9);


    /*
     * Display previous-alarm option.
     */
    StrLCD("2.P-A");


    /*
     * Move cursor to beginning of second line.
     */
    CmdLCD(GOTO_LINE2_POS0);


    /*
     * Display exit option.
     */
    StrLCD("3.EXIT");


    /*------------------------------------------------------
                    READ MENU OPTION
    ------------------------------------------------------*/

    /*
     * Wait for user to select an option.
     */
    keyV2 = KeyScan();


    /*
     * Clear menu.
     */
    CmdLCD(CLEAR_LCD);


    /*------------------------------------------------------
                    PROCESS ALARM MENU
    ------------------------------------------------------*/

    switch(keyV2)
    {

        /*==================================================
                    OPTION 1 - SET ALARM
        ==================================================*/

        case '1':

            /*
             * Ask for alarm hour.
             *
             * Valid range:
             *
             *      00 - 23
             */
            StrLCD("ENTER AH(00-23)");


            /*
             * Read alarm hour from keypad.
             *
             * ReadNum() reads multiple digits until
             * '=' is pressed.
             */
            alarm_hour = ReadNum();


            /*
             * Clear LCD.
             */
            CmdLCD(CLEAR_LCD);


            /*
             * Ask for alarm minute.
             *
             * Valid range:
             *
             *      00 - 59
             */
            StrLCD("ENTER AM(00-59)");


            /*
             * Read alarm minute.
             */
            alarm_min = ReadNum();


            /*
             * Clear LCD.
             */
            CmdLCD(CLEAR_LCD);


            /*
             * Enable alarm triggering.
             *
             * alarm_trigger = 1 means that main.c is
             * allowed to trigger the alarm when the RTC
             * reaches alarm_hour:alarm_min.
             */
            alarm_trigger = 1;

            break;


        /*==================================================
                    OPTION 2 - PREVIOUS ALARM
        ==================================================*/

        case '2':

            /*
             * Clear LCD.
             */
            CmdLCD(CLEAR_LCD);


            /*
             * Move cursor to beginning of first line.
             */
            CmdLCD(GOTO_LINE1_POS0);


            /*
             * Display heading.
             */
            StrLCD("PREV ALARM");


            /*
             * Move cursor to beginning of second line.
             */
            CmdLCD(GOTO_LINE2_POS0);


            /*------------------------------------------------
                        DISPLAY ALARM HOUR
            ------------------------------------------------*/

            /*
             * Display tens digit of alarm hour.
             *
             * Example:
             *
             * alarm_hour = 07
             *
             * 07 / 10 = 0
             */
            CharLCD((alarm_hour / 10) + '0');


            /*
             * Display units digit of alarm hour.
             *
             * 07 % 10 = 7
             */
            CharLCD((alarm_hour % 10) + '0');


            /*
             * Display ':' separator.
             */
            CharLCD(':');


            /*------------------------------------------------
                        DISPLAY ALARM MINUTE
            ------------------------------------------------*/

            /*
             * Display tens digit of minute.
             */
            CharLCD((alarm_min / 10) + '0');


            /*
             * Display units digit of minute.
             */
            CharLCD((alarm_min % 10) + '0');


            /*
             * Keep previous alarm visible for 3 seconds.
             */
            delay_s(3);


            /*
             * Clear LCD.
             */
            CmdLCD(CLEAR_LCD);

            break;


        /*==================================================
                        OPTION 3 - EXIT
        ==================================================*/

        case '3':

            /*
             * Exit the alarm menu.
             *
             * break exits the switch and then the function
             * returns to its caller.
             */
            break;


        /*==================================================
                    INVALID OPTION
        ==================================================*/

        default:

            /*
             * Display error message.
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

} /* End of alarm() */
