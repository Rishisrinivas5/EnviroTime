
#include <string.h>

#include "lcd.h"
#include "lcd_defines.h"
#include "types.h"
#include "adc.h"
#include "kpm.h"

#include <lpc214x.h>

#include "delay.h"


/*----------------------------------------------------------
                    BUZZER DEFINITION
----------------------------------------------------------*/

/*
 * BUZ is defined as P0.2 in this file.
 *
 * NOTE:
 * In main.c, BUZ was defined as 19 (P0.19).
 * So this definition is different from main.c.
 *
 * Also, this BUZ definition is not actually used in the
 * normal password-attempt section; it is used when the
 * system gets locked.
 */
#define BUZ 2


/*----------------------------------------------------------
                    FUNCTION DECLARATION
----------------------------------------------------------*/

/*
 * ReadNum1() is used to read numeric input from the keypad.
 *
 * The actual implementation of ReadNum1() should be present
 * in another source file.
 */
u32 ReadNum1(void);


/*----------------------------------------------------------
                    EXTERNAL VARIABLE
----------------------------------------------------------*/

/*
 * saved_password is defined in main.c:
 *
 *      u32 saved_password = 1111;
 *
 * 'extern' tells the compiler that the variable is defined
 * in another source file.
 *
 * This file can therefore access the same global variable.
 */
extern u32 saved_password;


/*==========================================================
                    PASSWORD FUNCTION
==========================================================*/

/*
 * Function:
 *
 *      enter_password()
 *
 * Purpose:
 *
 *      1. Ask the user to enter the password.
 *      2. Read the password from keypad.
 *      3. Compare it with saved_password.
 *      4. Allow maximum 3 attempts.
 *      5. If correct -> return to caller.
 *      6. If all 3 attempts fail -> lock the system.
 */
void enter_password(void)
{
    /*
     * Stores the password entered by the user.
     */
    u32 entered_password;


    /*
     * Counts password attempts.
     *
     * attempt = 0 -> first attempt
     * attempt = 1 -> second attempt
     * attempt = 2 -> third attempt
     */
    int attempt;


    /*------------------------------------------------------
                    PASSWORD ATTEMPTS
    ------------------------------------------------------*/

    /*
     * Allow the user a maximum of 3 attempts.
     */
    for(attempt = 0; attempt < 3; attempt++)
    {

        /*
         * Display password prompt on LCD.
         */
        StrLCD("ENTER PASSWORD");


        /*
         * Read numeric password from keypad.
         *
         * ReadNum1() handles the keypad input and returns
         * the entered number.
         *
         * Example:
         *
         * User presses:
         *
         *      1 -> 1 -> 1 -> 1
         *
         * ReadNum1() returns:
         *
         *      1111
         */
        entered_password = ReadNum1();


        /*
         * Clear LCD after password entry.
         */
        CmdLCD(CLEAR_LCD);


        /*--------------------------------------------------
                    PASSWORD COMPARISON
        --------------------------------------------------*/

        /*
         * Compare entered password with the password
         * stored in saved_password.
         */
        if(entered_password == saved_password)
        {

            /*
             * Password is correct.
             */
            StrLCD("CORRECT PASSWORD");


            /*
             * Keep the message visible for 1 second.
             */
            delay_s(1);


            /*
             * Clear LCD.
             */
            CmdLCD(CLEAR_LCD);


            /*
             * Password authentication is successful.
             *
             * return sends control back to the function
             * that called enter_password().
             *
             * In this project:
             *
             *      main()
             *        |
             *        +--> enter_password()
             *                   |
             *                   +--> return
             *        |
             *        +--> display menu
             */
            return;
        }


        /*--------------------------------------------------
                    INCORRECT PASSWORD
        --------------------------------------------------*/

        else
        {

            /*
             * Password does not match saved_password.
             */
            StrLCD("INCRT PASSWORD");


            /*
             * Keep incorrect-password message on LCD
             * for 2 seconds.
             */
            delay_s(2);


            /*
             * The following buzzer code is currently
             * commented out.
             *
             * If enabled, buzzer would be turned ON here.
             */
            // IOSET0 = (1 << BUZ);


            /*
             * Wait for 2 seconds.
             */
            // delay_s(2);


            /*
             * The following code is also commented out.
             *
             * It would turn the buzzer OFF.
             */
            // IOCLR0 = (1 << BUZ);


            /*
             * Clear LCD before starting the next attempt.
             */
            CmdLCD(CLEAR_LCD);
        }

    } /* End of for loop */


    /*------------------------------------------------------
                    SYSTEM LOCK
    ------------------------------------------------------*/

    /*
     * If program reaches this point, all 3 password
     * attempts were incorrect.
     */
    StrLCD("SYSTEM LOCKED");


    /*
     * Turn ON the buzzer.
     *
     * BUZ = 2 in this file, therefore:
     *
     *      P0.2 = HIGH
     */
    IOSET0 = (1 << BUZ);


    /*
     * Keep buzzer ON for 5 seconds.
     */
    delay_s(5);


    /*
     * Turn OFF buzzer.
     */
    IOCLR0 = (1 << BUZ);


    /*
     * Permanently stop the system.
     *
     * while(1) creates an infinite loop.
     *
     * Therefore, after 3 wrong passwords, the program
     * never returns to main().
     */
    while(1);

} /* End of enter_password() */
