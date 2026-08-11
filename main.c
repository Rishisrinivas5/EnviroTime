
#include <lpc214x.h>
#include <string.h>

#include "lcd.h"
#include "lcd_defines.h"
#include "types.h"
#include "adc.h"
#include "kpm.h"
#include "delay.h"
#include "adc_defines.h"
#include "myheader.h"


/*----------------------------------------------------------
                    PIN DEFINITIONS
----------------------------------------------------------*/

/*
 * SW   -> Main/menu switch
 * ASW  -> Alarm stop switch
 * BUZ  -> Buzzer output pin
 */
#define SW  5
#define ASW 6
#define BUZ 19


/*----------------------------------------------------------
                    GLOBAL VARIABLES
----------------------------------------------------------*/

/*
 * RTC time variables
 */
s32 hour, min, sec;

/*
 * RTC date variables
 */
s32 date, month, year;

/*
 * Day of week
 */
s32 day;


/*
 * Alarm time.
 *
 * These are kept separate from the RTC variables.
 * The alarm is triggered when:
 *
 *      current hour == alarm_hour
 *      current minute == alarm_min
 */
s32 alarm_hour, alarm_min;


/*
 * Default password.
 *
 * Since this is global, other functions such as
 * enter_password() and change_password() can access it.
 */
u32 saved_password = 1111;


/*
 * Temperature variables.
 *
 * tDegC -> temperature in Celsius
 * tDegF -> temperature in Fahrenheit
 */
s32 tDegC, tDegF;


/*
 * alarm_active:
 *      0 -> alarm is not active
 *      1 -> alarm is currently ringing
 *
 * alarm_trigger:
 *      Used to make sure the alarm is triggered only once
 *      during the matching hour/minute.
 */
u32 alarm_active = 0, alarm_trigger = 1;


/*----------------------------------------------------------
                    FUNCTION PROTOTYPES
----------------------------------------------------------*/

/*
 * Password and menu related functions
 */
void enter_password(void);
void change_time(void);
void alarm(void);
void change_password(void);


/*
 * RTC related functions
 */
void RTC_Init(void);

void GetRTCTimeInfo(s32 *, s32 *, s32 *);
void DisplayRTCTime(u32, u32, u32);

void GetRTCDateInfo(s32 *, s32 *, s32 *);
void DisplayRTCDate(u32, u32, u32);

void GetRTCDay(s32 *);
void DisplayRTCDay(u32);


/*
 * Temperature related functions
 */
void Read_LM35NP(s32 *, s32 *);
void DisplayTempLM35(s32);


/*----------------------------------------------------------
                    DAY OF WEEK
----------------------------------------------------------*/

/*
 * String representation of days.
 *
 * week[0] = "SUN"
 * week[1] = "MON"
 * ...
 * week[6] = "SAT"
 */
char week[][4] = {
    "SUN",
    "MON",
    "TUE",
    "WED",
    "THU",
    "FRI",
    "SAT"
};


/*
 * Enumeration corresponding to the above array.
 *
 * SUN = 0
 * MON = 1
 * ...
 * SAT = 6
 */
enum days {
    SUN,
    MON,
    TUE,
    WED,
    THU,
    FRI,
    SAT
};


/*
 * CGRAM lookup table.
 *
 * This can be used to create a custom character
 * in the LCD.
 */
u8 cgramLUT[8] = {
    0x06,
    0x09,
    0x09,
    0x06,
    0x00,
    0x00,
    0x00,
    0x00
};


/*----------------------------------------------------------
                    CLOCK DEFINITIONS
----------------------------------------------------------*/

/*
 * Crystal frequency = 12 MHz
 */
#define FOSC 12000000


/*
 * CPU clock frequency.
 *
 * CCLK = FOSC * 5
 *      = 12 MHz * 5
 *      = 60 MHz
 */
#define CCLK (FOSC*5)


/*
 * Peripheral clock.
 *
 * PCLK = CCLK / 4
 *      = 60 MHz / 4
 *      = 15 MHz
 */
#define PCLK (CCLK/4)


/*
 * RTC prescaler values.
 *
 * These are required for RTC configuration on
 * LPC2129.
 */
#define PREINT_VAL  ((int)((PCLK / 32768) - 1))

#define PREFRAC_VAL \
    (PCLK - ((PREINT_VAL + 1) * 32768))


/* RTC Control Register bits */

#define RTC_ENABLE  (1 << 0)
#define RTC_RESET   (1 << 1)
#define RTC_CLKSRC  (1 << 4)


/*
 * Controller being used in this project.
 */
#define CPU LPC2148


/*==========================================================
                        MAIN FUNCTION
==========================================================*/

int main(void)
{
    /*
     * Stores the key returned from the keypad.
     */
    u8 keyV;

   


    /*------------------------------------------------------
                    HARDWARE INITIALIZATION
    ------------------------------------------------------*/

    /*
     * Initialize the RTC.
     *
     * After initialization, RTC starts maintaining
     * time/date information.
     */
    RTC_Init();


    /*
     * Initialize the LCD.
     *
     * Required before sending commands/data to LCD.
     */
    InitLCD();


    /*
     * Initialize the keypad module.
     *
     * Required before scanning keypad keys.
     */
    InitKPM();


    /*
     * These functions can be used to initially set
     * RTC time/date/day.
     *
     * They are commented because they should not be
     * executed every time the controller starts.
     *
     * If enabled, they will overwrite the RTC values.
     */
    // SetRTCTimeInfo(14, 41, 0);
    // SetRTCDateInfo(13, 5, 2026);
    // SetRTCDay(WED);


    /*------------------------------------------------------
                    BUZZER PIN CONFIGURATION
    ------------------------------------------------------*/

    /*
     * Configure P0.19 as OUTPUT.
     *
     * BUZ = 19
     *
     * IODIR0:
     *      1 -> output
     *      0 -> input
     */
    IODIR0 |= (1 << BUZ);


    /*======================================================
                        MAIN LOOP
    ======================================================*/

    /*
     * The complete application continuously runs inside
     * this infinite loop.
     */
    while(1)
    {

        /*--------------------------------------------------
                        RTC TIME
        --------------------------------------------------*/

        /*
         * Read current time from RTC registers.
         *
         * HOUR -> hour
         * MIN  -> minute
         * SEC  -> second
         *
         * Values are copied into:
         *      hour
         *      min
         *      sec
         */
        GetRTCTimeInfo(&hour, &min, &sec);


        /*
         * Display current time on LCD.
         *
         * Format:
         *
         *      HH:MM:SS
         */
        DisplayRTCTime(hour, min, sec);


        /*--------------------------------------------------
                        RTC DATE
        --------------------------------------------------*/

        /*
         * Read current date from RTC.
         *
         * DOM   -> date
         * MONTH -> month
         * YEAR  -> year
         */
        GetRTCDateInfo(&date, &month, &year);


        /*
         * Display date on LCD.
         *
         * Format:
         *
         *      DD/MM/YYYY
         */
        DisplayRTCDate(date, month, year);


        /*--------------------------------------------------
                    DAY OF WEEK
        --------------------------------------------------*/

        /*
         * Read current day of week from RTC.
         */
        GetRTCDay(&day);


        /*
         * Display day on LCD.
         *
         * Example:
         *
         *      SUN
         *      MON
         *      TUE
         */
        DisplayRTCDay(day);


        /*--------------------------------------------------
                    TEMPERATURE DISPLAY
        --------------------------------------------------*/

        /*
         * Display the previously measured temperature.
         *
         * The actual ADC/L.M35 reading is performed
         * below every 5 seconds.
         */
        DisplayTempLM35(tDegC);


        /*
         * SEC contains the current RTC seconds.
         *
         * Every time SEC becomes a multiple of 5:
         *
         *      0, 5, 10, 15, 20, ...
         *
         * a new temperature reading is performed.
         */
        if(SEC % 5 == 0)
        {
            /*
             * Read LM35 temperature using ADC.
             *
             * tDegC -> Celsius
             * tDegF -> Fahrenheit
             */
            Read_LM35NP(&tDegC, &tDegF);
        }


        /*--------------------------------------------------
                    MAIN SWITCH / MENU
        --------------------------------------------------*/

        /*
         * Check SW pin.
         *
         * ((IOPIN0 >> SW) & 1)
         *
         * extracts the status of P0.5.
         *
         * If it is 0, the switch is pressed.
         */
        if(((IOPIN0 >> SW) & 1) == 0)
        {

            /*
             * Clear LCD before password entry.
             */
            CmdLCD(CLEAR_LCD);


            /*
             * Ask the user to enter the password.
             *
             * The implementation of this function is
             * present in another file/function.
             */
            enter_password();


            /*
             * After successful password entry,
             * clear the LCD and display the main menu.
             */
            CmdLCD(CLEAR_LCD);


            /*
             * Display:
             *
             *      1.RTC
             */
            StrLCD("1.RTC");


            /*
             * Move LCD cursor to required position
             * and display:
             *
             *      2.ALARM
             */
            CmdLCD(GOTO_LINE1_POS0 + 6);
            StrLCD("2.ALARM");


            /*
             * Display:
             *
             *      3.CHG PW
             */
            CmdLCD(GOTO_LINE2_POS0);
            StrLCD("3.CHG PW");


            /*
             * Display:
             *
             *      4.EXIT
             */
            CmdLCD(GOTO_LINE2_POS0 + 9);
            StrLCD("4.EXIT");


            /*
             * Wait for a key press from keypad.
             */
            keyV = KeyScan();


            /*
             * Clear LCD before processing the selected option.
             */
            CmdLCD(CLEAR_LCD);


            /*
             * Move cursor to first LCD position.
             */
            CmdLCD(GOTO_LINE1_POS0);


            /*----------------------------------------------
                        MENU PROCESSING
            ----------------------------------------------*/

            switch(keyV)
            {

                /*
                 * Key '1':
                 * Change RTC time/date/day.
                 */
                case '1':
                    change_time();
                    break;


                /*
                 * Key '2':
                 * Configure alarm.
                 */
                case '2':
                    alarm();
                    break;


                /*
                 * Key '3':
                 * Change password.
                 */
                case '3':
                    change_password();
                    break;


                /*
                 * Key '4':
                 * Exit menu and return to main loop.
                 */
                case '4':
                    break;


                /*
                 * Any other key is treated as invalid.
                 */
                default:
                    StrLCD("invalid choice");
                    delay_s(2);
                    CmdLCD(CLEAR_LCD);
                    break;
            }
        }


        /*==================================================
                        ALARM CHECKING
        ==================================================*/

        /*
         * Check whether alarm conditions are satisfied.
         *
         * Three conditions:
         *
         * 1. alarm_trigger must be 1
         * 2. Current hour must equal alarm hour
         * 3. Current minute must equal alarm minute
         *
         * Only when all three are true will the alarm
         * start.
         */
        if((alarm_trigger) &&
           (HOUR == alarm_hour) &&
           (MIN == alarm_min))
        {

            /*
             * Turn ON the buzzer.
             *
             * IOSET0 sets P0.19 HIGH.
             */
            IOSET0 = (1 << BUZ);


            /*
             * Clear LCD and display alarm message.
             */
            CmdLCD(CLEAR_LCD);
            StrLCD("ALARM.....");


            /*
             * Mark alarm as active.
             */
            alarm_active = 1;


            /*
             * Prevent the same alarm from repeatedly
             * triggering during the same minute.
             */
            alarm_trigger--;


            /*
             * Keep the alarm active while:
             *
             *      alarm_active == 1
             *      AND
             *      current hour == alarm hour
             *      AND
             *      current minute == alarm minute
             */
            while((alarm_active) &&
                  (HOUR == alarm_hour) &&
                  (MIN == alarm_min))
            {

                /*
                 * Check alarm stop switch.
                 *
                 * ASW = P0.6
                 *
                 * 0 means switch is pressed.
                 */
                if(((IOPIN0 >> ASW) & 1) == 0)
                {

                    /*
                     * Clear LCD.
                     */
                    CmdLCD(CLEAR_LCD);


                    /*
                     * Turn OFF buzzer.
                     */
                    IOCLR0 = (1 << BUZ);


                    /*
                     * Mark alarm as inactive.
                     */
                    alarm_active = 0;


                    /*
                     * Exit alarm loop.
                     */
                    break;
                }
            }
        }

    } /* End of while(1) */

} /* End of main() */


/*==========================================================
                        RTC FUNCTIONS
==========================================================*/


/*----------------------------------------------------------
                        RTC_Init()
----------------------------------------------------------*/

/*
 * Initializes the RTC peripheral.
 */
void RTC_Init(void)
{

    /*
     * Disable/reset RTC.
     *
     * RTC_RESET = 1
     */
    CCR = RTC_RESET;


#if (CPU == LPC2129)

    /*
     * LPC2129:
     *
     * Configure integer part of RTC prescaler.
     */
    PREINT = PREINT_VAL;


    /*
     * Configure fractional part of RTC prescaler.
     */
    PREFRAC = PREFRAC_VAL;


    /*
     * Enable RTC.
     */
    CCR = RTC_ENABLE;


#elif (CPU == LPC2148)

    /*
     * LPC2148:
     *
     * Enable RTC and select external RTC clock source.
     */
    CCR = RTC_ENABLE | RTC_CLKSRC;

#endif

}


/*----------------------------------------------------------
                    GetRTCTimeInfo()
----------------------------------------------------------*/

/*
 * Reads current RTC time.
 *
 * Parameters:
 *
 * hour   -> address where hour is stored
 * minute -> address where minute is stored
 * second -> address where second is stored
 */
void GetRTCTimeInfo(s32 *hour, s32 *minute, s32 *second)
{
    /*
     * Read RTC registers and store values
     * through pointers.
     */
    *hour   = HOUR;
    *minute = MIN;
    *second = SEC;
}


/*----------------------------------------------------------
                    DisplayRTCTime()
----------------------------------------------------------*/

/*
 * Displays time on LCD in:
 *
 *      HH:MM:SS
 *
 * Example:
 *
 *      14:35:09
 */
void DisplayRTCTime(u32 hour, u32 minute, u32 second)
{

    /*
     * Move LCD cursor to first line.
     */
    CmdLCD(GOTO_LINE1_POS0);


    /*
     * Display hour tens digit.
     *
     * Example:
     * hour = 14
     * hour/10 = 1
     *
     * 1 + '0' -> character '1'
     */
    CharLCD((hour / 10) + '0');


    /*
     * Display hour units digit.
     *
     * 14 % 10 = 4
     */
    CharLCD((hour % 10) + '0');


    /*
     * Display colon.
     */
    CharLCD(':');


    /*
     * Display minute.
     */
    CharLCD((minute / 10) + '0');
    CharLCD((minute % 10) + '0');


    /*
     * Display colon.
     */
    CharLCD(':');


    /*
     * Display seconds.
     */
    CharLCD((second / 10) + '0');
    CharLCD((second % 10) + '0');
}


/*----------------------------------------------------------
                    GetRTCDateInfo()
----------------------------------------------------------*/

/*
 * Reads current RTC date.
 */
void GetRTCDateInfo(s32 *date, s32 *month, s32 *year)
{
    /*
     * DOM   -> Day of Month
     * MONTH -> Current month
     * YEAR  -> Current year
     */
    *date  = DOM;
    *month = MONTH;
    *year  = YEAR;
}


/*----------------------------------------------------------
                    DisplayRTCDate()
----------------------------------------------------------*/

/*
 * Displays date on LCD in:
 *
 *      DD/MM/YYYY
 *
 * Example:
 *
 *      13/05/2026
 */
void DisplayRTCDate(u32 date, u32 month, u32 year)
{

    /*
     * Move cursor to second LCD line.
     */
    CmdLCD(GOTO_LINE2_POS0);


    /*
     * Display date.
     */
    CharLCD((date / 10) + '0');
    CharLCD((date % 10) + '0');


    /*
     * Display separator.
     */
    CharLCD('/');


    /*
     * Display month.
     */
    CharLCD((month / 10) + '0');
    CharLCD((month % 10) + '0');


    /*
     * Display separator.
     */
    CharLCD('/');


    /*
     * Display four digits of year.
     *
     * Example:
     *
     * year = 2026
     *
     * (year/1000)%10 -> 2
     * (year/100)%10  -> 0
     * (year/10)%10   -> 2
     * year%10        -> 6
     */
    CharLCD(((year / 1000) % 10) + '0');
    CharLCD(((year / 100) % 10) + '0');
    CharLCD(((year / 10) % 10) + '0');
    CharLCD((year % 10) + '0');
}


/*----------------------------------------------------------
                        GetRTCDay()
----------------------------------------------------------*/

/*
 * Reads current day of week from RTC.
 *
 * DOW returns a value corresponding to:
 *
 * 0 -> SUN
 * 1 -> MON
 * 2 -> TUE
 * ...
 * 6 -> SAT
 */
void GetRTCDay(s32 *day)
{
    *day = DOW;
}


/*----------------------------------------------------------
                    DisplayRTCDay()
----------------------------------------------------------*/

/*
 * Displays day of week on LCD.
 *
 * Example:
 *
 * day = 3
 *
 * week[3] = "WED"
 */
void DisplayRTCDay(u32 day)
{

    /*
     * Move cursor to required position on second line.
     */
    CmdLCD(GOTO_LINE2_POS0 + 11);


    /*
     * Display the corresponding day string.
     */
    StrLCD(week[day]);
}


/*==========================================================
                    TEMPERATURE FUNCTIONS
==========================================================*/


/*----------------------------------------------------------
                    Read_LM35NP()
----------------------------------------------------------*/

/*
 * Reads temperature from LM35 sensor using ADC.
 *
 * Parameters:
 *
 * tDegC -> stores temperature in Celsius
 * tDegF -> stores temperature in Fahrenheit
 */
void Read_LM35NP(s32 *tDegC, s32 *tDegF)
{

    /*
     * ADC digital values from two ADC channels.
     */
    u16 dVal1, dVal2;


    /*
     * ADC voltage values.
     */
    f32 eAR1, eAR2;


    /*
     * Static variable.
     *
     * It retains its value between function calls.
     *
     * flag = 0 -> ADC not initialized
     * flag = 1 -> ADC already initialized
     */
    static s32 flag = 0;


    /*
     * Initialize ADC only once.
     */
    if(flag == 0)
    {
        Init_ADC();

        /*
         * Remember that ADC has been initialized.
         */
        flag = 1;
    }


    /*
     * Read ADC channel 1.
     *
     * dVal1 -> digital ADC value
     * eAR1  -> corresponding analog voltage
     */
    Read_ADC(1, &dVal1, &eAR1);


    /*
     * Read ADC channel 2.
     *
     * dVal2 -> digital ADC value
     * eAR2  -> corresponding analog voltage
     */
    Read_ADC(2, &dVal2, &eAR2);


    /*
     * Calculate temperature in Celsius.
     *
     * Difference between the two ADC voltages is used.
     *
     * LM35 conversion:
     *
     * approximately 10 mV / degree Celsius.
     *
     * Multiplying by 100 converts voltage to
     * temperature in Celsius.
     */
    *tDegC = (s32)(((eAR1 - eAR2) * 100) + 0.5);


    /*
     * If calculated temperature is very close to zero,
     * force it to exactly zero.
     */
    if((*tDegC > -0.5) && (*tDegC < 0.5))
        *tDegC = 0;


    /*
     * Convert Celsius to Fahrenheit.
     *
     * Formula:
     *
     * Fahrenheit = (Celsius * 9/5) + 32
     *
     * +0.5 is added before conversion to integer
     * for rounding.
     */
    *tDegF = (s32)((((*tDegC * (9 / 5.0)) + 32.0) + 0.5));
}


/*----------------------------------------------------------
                    DisplayTempLM35()
----------------------------------------------------------*/

/*
 * Displays temperature on LCD.
 *
 * Example:
 *
 *      T:25°C
 */
void DisplayTempLM35(s32 temp)
{

    /*
     * Move LCD cursor to position 10 of first line.
     */
    CmdLCD(GOTO_LINE1_POS0 + 10);


    /*
     * Display:
     *
     * T:
     */
    CharLCD('T');
    CharLCD(':');


    /*
     * Display temperature value.
     *
     * Example:
     *
     * temp = 25
     *
     * S32LCD() displays "25"
     */
    S32LCD(temp);


    /*
     * Display degree symbol.
     *
     * 0xDF is commonly used as the degree symbol
     * in HD44780-compatible LCDs.
     */
    CharLCD(0xDF);


    /*
     * Display Celsius unit.
     */
    CharLCD('C');


    /*
     * Wait for 1 second.
     */
    delay_s(1);
}

