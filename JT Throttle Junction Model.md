
JT Temperature Junction Model V2

Temperature of Cells -avg and High
PCB temperature of Inverter
Motor Temperature 
Current Pack amperage 
Pack SOC
Current Torque 
Current RPM <—- not yet once we figure out speed mode

Future 
Temperature of Coolant
Pump current and Duty Cycle

So the torque produced from a throttle command will be reduced based on 2 temperature curves and our batteries voltage / state of charge curve. 

## Battery Voltage Torque Reduction
$$ reudction(t) = klog(248.0 - x) + 1 $$



Current Throttle Voltage
