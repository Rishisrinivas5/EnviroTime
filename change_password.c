
#include "lcd.h"
#include "lcd_defines.h"
#include "types.h"
#include "adc.h"
#include "kpm.h"
#include "delay.h"


/*----------------------------------------------------------
                    FUNCTION DECLARATION
----------------------------------------------------------*/

/*
 * ReadNum1() reads a numeric value from the keypad.
 *
 * In this project it is used for password entry.
 *
 * The entered digits are displayed as '*' on the LCD.
 */
u32 ReadNum1(void);


/*----------------------------------------------------------
                    EXTERNAL PASSWORD
----------------------------------------------------------*/

/*
 * saved_password is actually defined in main.c:
 *
 *      u32 saved_password = 1111;
 *
 * 'extern' tells the compiler that the variable exists
 * in another source file.
 *
 * Therefore this function can directly read and modify
 * the same password.
 */
extern u32 saved_password;


/*==========================================================
                    CHANGE PASSWORD
==========================================================*/

/*
 * Function:
 *      change_password()
 *
 * Purpose:
 *      Allows the user to change the existing password.
 *
 * Complete process:
 *
 *      1. Enter current password
 *      2. Verify current password
 *      3. Enter new password
 *      4. Confirm new password
 *      5. Compare new and confirmation passwords
 *      6. Make sure new password is not same as old
 *      7. Save the new password
 */
void change_password(void)
{
    /*
     * current -> password currently stored
     * newpwd  -> new password entered by user
     * confirm -> confirmation of new password
     */
    u32 current, newpwd, confirm;


    /*
     * Keep asking for input until the password is
     * successfully changed.
     */
    while(1)
    {

        /*--------------------------------------------------
                    ENTER CURRENT PASSWORD
        --------------------------------------------------*/

        /*
         * Clear LCD before displaying the prompt.
         */
        CmdLCD(CLEAR_LCD);


        /*
         * Ask user to enter the existing password.
         */
        StrLCD("ENTER CUR PWD");


        /*
         * Read password through keypad.
         *
         * ReadNum1() hides the entered digits using '*'.
         */
        current = ReadNum1();


        /*
         * Clear LCD after password entry.
         */
        CmdLCD(CLEAR_LCD);


        /*--------------------------------------------------
                    VERIFY CURRENT PASSWORD
        --------------------------------------------------*/

        /*
         * Compare the entered current password with
         * the password stored in saved_password.
         */
        if(current != saved_password)
        {

            /*
             * Current password is incorrect.
             */
            StrLCD("INVALID CUR PSW");


            /*
             * continue skips the remaining statements
             * in this iteration and starts the while loop
             * again.
             *
             * Therefore the user is asked for the current
             * password again.
             */
            continue;
        }


        /*--------------------------------------------------
                    ENTER NEW PASSWORD
        --------------------------------------------------*/

        /*
         * Current password is correct.
         *
         * Ask the user for a new password.
         */
        StrLCD("ENTER NEW PSW");


        /*
         * Read the new password from keypad.
         */
        newpwd = ReadNum1();


        /*
         * Clear LCD.
         */
        CmdLCD(CLEAR_LCD);


        /*--------------------------------------------------
                    CONFIRM NEW PASSWORD
        --------------------------------------------------*/

        /*
         * Ask the user to enter the new password again.
         *
         * This prevents accidental password changes due
         * to typing the new password incorrectly.
         */
        StrLCD("CONFIRM NEW PSW");


        /*
         * Read confirmation password.
         */
        confirm = ReadNum1();


        /*
         * Clear LCD.
         */
        CmdLCD(CLEAR_LCD);


        /*--------------------------------------------------
                    CHECK PASSWORD MATCH
        --------------------------------------------------*/

        /*
         * Compare new password with confirmation.
         */
        if(newpwd != confirm)
        {

            /*
             * The two passwords are different.
             */
            CmdLCD(CLEAR_LCD);

            StrLCD("MISMATCH");


            /*
             * Restart the while loop.
             *
             * User must start the password-change process
             * again from the current-password step.
             */
            continue;
        }


        /*--------------------------------------------------
                    CHECK OLD PASSWORD
        --------------------------------------------------*/

        /*
         * Prevent the user from setting the new password
         * to exactly the same value as the old password.
         */
        if(newpwd == saved_password)
        {

            /*
             * New password is identical to old password.
             */
            CmdLCD(CLEAR_LCD);

            StrLCD("NEW SAME AS OLD");


            /*
             * Restart the password-change process.
             */
            continue;
        }


        /*--------------------------------------------------
                    SAVE NEW PASSWORD
        --------------------------------------------------*/

        /*
         * All checks have passed.
         *
         * Update the global password.
         *
         * Since saved_password is declared as extern,
         * this modifies the variable that was defined
         * in main.c.
         */
        saved_password = newpwd;


        /*
         * Clear LCD.
         */
        CmdLCD(CLEAR_LCD);


        /*
         * Inform user that password was changed.
         */
        StrLCD("PASSWORD CHANGED");


        /*
         * Keep message visible for 2 seconds.
         */
        delay_s(2);


        /*
         * Clear LCD.
         */
        CmdLCD(CLEAR_LCD);


        /*
         * Password change completed successfully.
         *
         * break exits the while(1) loop and returns
         * control to the function that called
         * change_password().
         *
         * In this project:
         *
         *      main()
         *        |
         *        +--> change_password()
         *                    |
         *                    +--> break
         *                    |
         *                    +--> return to main()
         */
        break;
    }

} /* End of change_password() */
