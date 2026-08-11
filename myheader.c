
// myheader.c

#include <lpc214x.h>
#include <string.h>

#include "lcd.h"
#include "lcd_defines.h"
#include "types.h"
#include "adc.h"
#include "kpm.h"
#include "delay.h"
#include "adc_defines.h"


/*==========================================================
                    RTC SETTING FUNCTIONS
==========================================================*/


/*----------------------------------------------------------
                    SetRTCTimeInfo()
----------------------------------------------------------*/

/*
 * Function:
 *      SetRTCTimeInfo()
 *
 * Purpose:
 *      Sets the current time in the LPC2148 RTC.
 *
 * Parameters:
 *      hour   -> hour value
 *      minute -> minute value
 *      second -> second value
 *
 * Example:
 *
 *      SetRTCTimeInfo(14, 30, 45);
 *
 * Sets the RTC time to:
 *
 *      14:30:45
 */
void SetRTCTimeInfo(u32 hour, u32 minute, u32 second)
{
    /*
     * HOUR, MIN and SEC are RTC hardware registers
     * provided by the LPC2148.
     *
     * Writing values to these registers changes
     * the RTC time.
     */
    HOUR = hour;
    MIN  = minute;
    SEC  = second;
}


/*----------------------------------------------------------
                    SetRTCDateInfo()
----------------------------------------------------------*/

/*
 * Function:
 *      SetRTCDateInfo()
 *
 * Purpose:
 *      Sets the current date in the LPC2148 RTC.
 *
 * Parameters:
 *      date  -> day of the month
 *      month -> month number
 *      year  -> year
 *
 * Example:
 *
 *      SetRTCDateInfo(11, 8, 2026);
 *
 * Sets the RTC date to:
 *
 *      11/08/2026
 */
void SetRTCDateInfo(u32 date, u32 month, u32 year)
{
    /*
     * DOM, MONTH and YEAR are RTC hardware registers.
     */
    DOM   = date;
    MONTH = month;
    YEAR  = year;
}


/*----------------------------------------------------------
                        SetRTCDay()
----------------------------------------------------------*/

/*
 * Function:
 *      SetRTCDay()
 *
 * Purpose:
 *      Sets the day of the week in the RTC.
 *
 * The value normally corresponds to:
 *
 *      0 -> SUN
 *      1 -> MON
 *      2 -> TUE
 *      3 -> WED
 *      4 -> THU
 *      5 -> FRI
 *      6 -> SAT
 *
 * Example:
 *
 *      SetRTCDay(3);
 *
 * Sets the RTC day to Wednesday.
 */
void SetRTCDay(u32 day)
{
    /*
     * DOW is the RTC Day Of Week register.
     */
    DOW = day;
}

