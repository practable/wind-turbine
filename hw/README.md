# hardware

## Wind tunnel

The wind tunnel will be implemented in two stages: 1. a linear, through-flow tunnel that consists of the test section with turbine and generator as well as an inlet section on one side of the test section and the fan on the other, 2. this section will then become a part of the recirculating tunnel design at a later date. 

### Linear/through-flow tunnel design

<div>
<img src="../img/wind-tunnel-linear.png" alt="linear wind tunnel" height="450"/>
</div>

### Wind tunnel drive system specification

A [T-motor MN4014-400KV](./docs/tmotor-MN4014-9-400KV-Specs.png) brushless DC (BLDC) motor is used as the wind driver in our system. Predicted performance across a range of generated wind speeds is provided [here](./docs/Wind_Tunnel_Drive_Specs.pdf).

### Recirculating wind tunnel

Design of the recirculating wind tunnel is derived from: 

```
M. A. Gonzalez Hernandez, A. I. Moreno Lopez, A. A., J. M. Perales Perales, Y. Wu, and S. Xiaoxiao, ‘Design Methodology for a Quick and Low-Cost Wind Tunnel’, Wind Tunnel Designs and Their Diverse Engineering Applications. InTech, Mar. 06, 2013. doi: 10.5772/54169. 
```

The above chapter is available in docs [here](./docs/wind_tunnel_design.pdf)


## Electronics


### prototype electronics

The core components for controlling fan speed, measuring wind speed and generated voltage are:

 - ESC is an [AIR 40A](https://store.tmotor.com/product/air-40a-6s-esc.html) 600Hz, 2-6S, No BEC. Supply voltage can therefore be between approximately 7.4V and 22.2V nominal (up to 25.2V max).

 - BLDC is [MN4014 KV400](https://store.tmotor.com/product/mn4014-kv400-motor-navigator-type.html) with rated voltage of 4-8S.

 - [Nano Every](https://docs.arduino.cc/hardware/nano-every/), microcontroller, 5V logic for control and data streaming.

 - Pitot tube for wind speed measurements. Arduino library [ms4525do](https://github.com/bolderflight/ms4525do) used to integrate into firmware.

 - Micro-servos used to control pitch and yaw of turbine.

<div>
<img src="../img/wind-turbine-prototype-electronics-schematic.png" alt="electronics prototype" height="450"/>
</div>

### PCB design for production

<div>
<img src="../img/wind-turbine-pcb-design.png" alt="pcb design" height="450"/>
</div>


