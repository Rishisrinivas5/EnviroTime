# EnviroTime (LPC2148 Digital Clock, Alarm & Temperature Monitoring System)

**Author:** Rishi  
**Platform:** LPC2148 ARM7  
**Language:** Embedded C

---

## 📌 Project Overview

This project is an LPC2148-based embedded system that combines a Real-Time Clock (RTC), 16×2 LCD, 4×4 matrix keypad, password protection, alarm functionality, buzzer control, and LM35 temperature monitoring.

The system continuously displays:

- Current time
- Current date
- Day of the week
- Temperature in °C

The user can access protected settings using a password and can configure the RTC, alarm, and password through the keypad.

---

## ✨ Features

- Real-Time Clock using LPC2148 RTC
- 24-hour time format
- Date, month and year display
- Day-of-week display
- 4×4 matrix keypad interface
- 16×2 LCD interface
- Password-protected settings
- Three password attempts
- System lock after failed authentication
- Password change functionality
- Alarm setting and previous-alarm display
- Buzzer-based alarm indication
- Alarm stop switch
- LM35 temperature monitoring
- ADC-based temperature measurement
- Modular Embedded C implementation

---

## 🏗️ Hardware Used

| Component | Purpose |
|---|---|
| LPC2148 | Main microcontroller |
| 16×2 LCD | Display |
| 4×4 Keypad | User input |
| RTC | Time and date management |
| LM35 | Temperature sensing |
| ADC | Analog-to-digital conversion |
| Buzzer | Alarm indication |
| Switches | Settings access and alarm control |

---

## 📁 Project Structure

```text
LPC2148-RTC-Alarm-Temperature/
│
├── main.c
│
├── lcd.c
├── lcd.h
├── lcd_defines.h
│
├── kpm.c
├── kpm.h
├── kpm_defines.h
│
├── adc.c
├── adc.h
├── adc_defines.h
│
├── delay.c
├── delay.h
│
├── myheader.c
├── myheader.h
│
├── enter_password.c
├── change_password.c
├── change_time.c
├── alarm.c
│
├── types.h
├── defines.h
│
└── README.md
```

---

# 🔄 Complete Project Execution Flowchart

```text
POWER ON
                             │
                             ▼
                    LPC2148 INITIALIZATION
                             │
          ┌─────────────────┼─────────────────┐
          │                 │                 │
          ▼                 ▼                 ▼
       RTC Init          LCD Init          Keypad Init
          │                 │                 │
          └─────────────────┼─────────────────┘
                             │
                             ▼
                       Configure Buzzer
                             │
                             ▼
                      ┌──────────────┐
                      │  MAIN LOOP   │
                      └──────┬───────┘
                             │
                             ▼
                  Read RTC Time / Date / Day
                             │
                             ▼
                     Display on LCD
                             │
                             ▼
                   Check Temperature
                             │
                             ▼
                    SEC % 5 == 0 ?
                       /         \
                     NO           YES
                     │             │
                     │             ▼
                     │        Read ADC
                     │             │
                     │             ▼
                     │       Calculate °C/°F
                     │             │
                     │             ▼
                     │        Display Temp
                     │
                     ▼
                 Check SW
                     │
              ┌──────┴──────┐
             NO             YES
             │               │
             │               ▼
             │        Enter Password
             │               │
             │          ┌────┴────┐
             │         WRONG   CORRECT
             │           │        │
             │           │        ▼
             │           │     Main Menu
             │           │        │
             │           │   ┌────┼────┐
             │           │   │    │    │
             │           │   ▼    ▼    ▼
             │           │ RTC Alarm CHG PW
             │           │   │    │    │
             │           │   └────┼────┘
             │           │        │
             └───────────┴────────┘
                         │
                         ▼
                    Check Alarm
                         │
                    Alarm Time?
                    /        \
                  NO          YES
                  │            │
                  │            ▼
                  │        Buzzer ON
                  │            │
                  │            ▼
                  │       Display ALARM
                  │            │
                  │            ▼
                  │      Stop Switch?
                  │        /       \
                  │      NO         YES
                  │      │           │
                  │      │           ▼
                  │      │       Buzzer OFF
                  │      │           │
                  └──────┴───────────┘
                             │
                             ▼
                         MAIN LOOP
```

---

## 🔐 Password Protection

The settings menu is protected by a password.

Default password:

```text
1111
```

The password is stored in the global variable:

```c
u32 saved_password = 1111;
```

The `enter_password()` function allows up to three attempts. If all attempts are incorrect, the system displays `SYSTEM LOCKED`, activates the buzzer for five seconds, and stops normal execution.

Password input is masked using `ReadNum1()`, so the LCD displays `*` instead of the entered digits.

---

## 🕐 RTC Functionality

The RTC manages:

- Hour
- Minute
- Second
- Date
- Month
- Year
- Day of week

Main RTC functions include:

```c
RTC_Init();
GetRTCTimeInfo();
DisplayRTCTime();
GetRTCDateInfo();
DisplayRTCDate();
GetRTCDay();
DisplayRTCDay();
SetRTCTimeInfo();
SetRTCDateInfo();
SetRTCDay();
```

### Day Mapping

```text
0 → SUN
1 → MON
2 → TUE
3 → WED
4 → THU
5 → FRI
6 → SAT
```

The RTC settings menu allows the user to change time, date, and day.

---

## ⏰ Alarm System

The alarm allows the user to configure:

```text
Hour   : 00–23
Minute : 00–59
```

The main program continuously compares the current RTC hour and minute with the configured alarm.

When the alarm time is reached:

1. Buzzer is switched ON.
2. LCD displays `ALARM.....`.
3. The system waits for the alarm stop switch.
4. Buzzer is switched OFF after the switch is pressed.

The `alarm_trigger` variable prevents repeated triggering during the same alarm minute.

---

## 🌡️ Temperature Monitoring

Temperature is measured using an LM35 sensor connected through the LPC2148 ADC.

The ADC provides a 10-bit digital value:

```text
0 to 1023
```

The analog voltage is calculated as:

```text
Voltage = ADC_Value × 3.3 / 1023
```

The project reads two ADC channels and calculates the temperature using the voltage difference:

```text
Temperature °C = (eAR1 - eAR2) × 100
```

Temperature measurement is periodically performed according to the RTC seconds.

---

## 🔢 Keypad

The project uses a 4×4 matrix keypad.

```text
┌─────┬─────┬─────┬─────┐
│  1  │  2  │  3  │  4  │
├─────┼─────┼─────┼─────┤
│  5  │  6  │  7  │  8  │
├─────┼─────┼─────┼─────┤
│  9  │  0  │  *  │  =  │
├─────┼─────┼─────┼─────┤
│  A  │  B  │  C  │  D  │
└─────┴─────┴─────┴─────┘
```

Important keypad functions:

```c
InitKPM();
KeyScan();
ReadNum();
ReadNum1();
```

`ReadNum()` is used for normal numeric input such as time, date, year, and alarm values.

`ReadNum1()` is used for password input and displays `*` characters.

---

## 📺 LCD Interface

The LCD driver is implemented in `lcd.c`.

Important functions:

| Function | Purpose |
|---|---|
| `InitLCD()` | Initializes LCD |
| `CmdLCD()` | Sends LCD commands |
| `CharLCD()` | Displays one character |
| `StrLCD()` | Displays a string |
| `WriteLCD()` | Writes data/command |
| `U32LCD()` | Displays unsigned integer |
| `S32LCD()` | Displays signed integer |
| `F32LCD()` | Displays floating-point value |
| `BuildCGRAM()` | Creates custom LCD characters |

The LCD is used to display the RTC values, temperature, menus, password prompts, alarm messages, and status messages.

---

## 🔑 Change Password

The change-password function performs the following checks:

1. Reads the current password.
2. Verifies the current password.
3. Reads the new password.
4. Reads the confirmation password.
5. Checks whether both new passwords match.
6. Checks that the new password is different from the old password.
7. Saves the new password.

The password is stored in RAM, so changing it does not make it permanent across a complete power cycle.

---

## 📋 Main Menu

After successful password authentication, the user gets the following menu:

```text
1.RTC
2.ALARM
3.CHG PW
4.EXIT
```

### Menu Operations

| Option | Function | Operation |
|---|---|---|
| `1` | RTC | Change time, date, or day |
| `2` | ALARM | Set or view alarm |
| `3` | CHG PW | Change password |
| `4` | EXIT | Return to normal display |

---

## ⚙️ Important Functions

### RTC

```c
RTC_Init();
GetRTCTimeInfo();
DisplayRTCTime();
GetRTCDateInfo();
DisplayRTCDate();
GetRTCDay();
DisplayRTCDay();
SetRTCTimeInfo();
SetRTCDateInfo();
SetRTCDay();
```

### LCD

```c
InitLCD();
CmdLCD();
CharLCD();
StrLCD();
WriteLCD();
```

### Keypad

```c
InitKPM();
KeyScan();
ReadNum();
ReadNum1();
```

### ADC / Temperature

```c
Init_ADC();
Read_ADC();
Read_LM35NP();
DisplayTempLM35();
```

### Password

```c
enter_password();
change_password();
```

### Alarm

```c
alarm();
```

### RTC Settings

```c
change_time();
```

---

## 🧩 Module Responsibilities

| File | Responsibility |
|---|---|
| `main.c` | Main application control and system loop |
| `lcd.c` | LCD driver |
| `kpm.c` | Matrix keypad driver |
| `adc.c` | ADC initialization and conversion |
| `alarm.c` | Alarm configuration and display |
| `change_time.c` | RTC time/date/day configuration |
| `change_password.c` | Password modification |
| `enter_password.c` | Password authentication |
| `myheader.c` | RTC setting functions |
| `delay.c` | Delay generation |
| Header files | Function declarations, macros and definitions |

---

## 🧠 Programming Concepts Demonstrated

This project demonstrates:

- Embedded C programming
- Modular programming
- Function decomposition
- Header files
- `extern` variables
- Global variables
- GPIO programming
- RTC interfacing
- ADC interfacing
- Matrix keypad scanning
- LCD interfacing
- Bit manipulation
- Macros
- Conditional compilation
- Polling
- Sensor interfacing
- Password authentication
- Alarm/event handling

---

## ⚠️ Implementation Notes

- Default password is `1111`.
- Password input is masked using `*`.
- Three incorrect password attempts lock the system.
- Time uses a 24-hour format.
- Day values range from `0` to `6`.
- Alarm uses hour and minute comparison.
- Temperature is measured through the ADC.
- The buzzer is controlled through an LPC2148 GPIO pin.
- The password is stored in RAM and is not persistent after power loss.
- The alarm is checked continuously inside the main loop.

---

## 🚀 Program Execution Summary

```text
POWER ON
   ↓
Initialize RTC, LCD, Keypad and Buzzer
   ↓
Display Current Time / Date / Day
   ↓
Monitor Temperature
   ↓
Check Settings Switch
   ↓
Password Authentication
   ↓
Main Menu
   │
   ├── RTC
   │    ├── Time
   │    ├── Date
   │    └── Day
   │
   ├── Alarm
   │    ├── Set Alarm
   │    └── Previous Alarm
   │
   ├── Change Password
   │
   └── Exit
   ↓
Monitor Alarm
   ↓
Alarm Time Reached?
   ↓
Buzzer ON
   ↓
Wait for Alarm Stop Switch
   ↓
Buzzer OFF
   ↓
Repeat Main Loop
```

---

## 🎯 Project Objective

The objective of this project is to design and implement a multifunctional LPC2148 embedded system capable of:

- Real-time clock management
- Password-protected user interaction
- Alarm configuration and control
- Temperature monitoring
- Keypad-based input
- LCD-based information display

The project demonstrates practical integration of multiple LPC2148 peripherals using Embedded C.

---

## 👨‍💻 Author

**Rishi**

**Project:** EnviroTime (LPC2148 Digital Clock, Alarm & Temperature Monitoring System)

**Platform:** LPC2148 ARM7

**Language:** Embedded C
