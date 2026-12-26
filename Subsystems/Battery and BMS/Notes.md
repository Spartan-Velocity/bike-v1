Cell Voltage Limits:
Maximum Cell Voltage - 4.200 Volts
Minimum Cell Voltage - 3.100 Volts
Max Cell Voltage While Charging - 3.625 Volts

General Balancing:

1. Balance Settings:
Enable Cell Balancing - Yes
Start balancing if at least one cell is above 3.500 Volts
Stop balancing when are cells are within 0.010 Volts 
Never balance indvidual cells below 3.200 Volts

2. Pack Voltage Limits:
Limit based on individual cell voltages - No
Limit based on cell voltages And pack voltage - Yes
Maximum Pack Voltage - 247.8 Volts
Minimum Pack voltage - 182.9 Volts
Max Pack Voltage While Charging - 223.0 Volts



Charge Enable:
Enable charge enable relay output - Yes
Trip relay off only when charge current limit hits 0 amps - No
Trip relay off if charge current limit hits 0 amps Or pack current exceds charge current limit by: 10 A

Allow relay to turn back on after 1 seconds IF: 
Charge current limit is above 1 Amps AND State of charge is below 1%

Max time relay can be re-engaged within 1 minuite: 3
Keep relay off at least 1 seconds after over-current event



Discharge Limits:

Basic Limit Settings:
Maximum Continuous Discharge Limit[A]: 110
Note - The actual limit caculated by the BMS may be lower than this value. If pulse limits are enabled the value may be higher
Maximum Analog Output DCL[A]: 0

Temperature Derate Settings:
-40C -> (0A Limit)
-35C -> (0A Limit)
-30C -> (0A Limit)
-25C -> (0A Limit)
-20C -> (10A Limit)
-15C -> (25A Limit)
-10C -> (25A Limit)
-5 -> (110A Limit)
0 -> (110A Limit)
5 -> (110A Limit)
10 -> (110A Limit)
15 -> (110A Limit)
20 -> (110A Limit)
25 -> (96.25A Limit)
30 -> (82.5A Limit)
35 -> (68.75A Limit)
40 -> (55A Limit)
45 -> (41.25A Limit)
50 -> (27.5A Limit)
55 -> (13.75A Limit)
60 -> (0A Limit)


Canbus Messages:
|Enabled|  |ID   |  |Length|  |Byte0        |  |Byte1      |  |Byte2       |  |Byte3      |  |Byte4      |  |Byte5         |  |Byte6        |  |Byte7   |
 
 Yes        0x019    8         Average Tem      Maximum Pac    Pack SOC        High Temper    Low Tempera    High Cell Volt    Low Cell Volt    Checksum
 
 Yes        0x020    8         DTC Flags #1     Blank          DTC Flags #2    Dl USE         Blank          Blank             Blank            Checksum
 

