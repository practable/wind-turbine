# Wind Turbine PCB Build Document

## PCB Render
<img width="1386" height="849" alt="image" src="https://github.com/user-attachments/assets/d0024468-1351-4167-816f-7665fcd213db" />



## BOM / Parts to populate (not including pre-fabbed items)

| ID               | Component                       | Supplier Code | Supplier LInk                                               |
|---               |---                              |---            |---                                                          |
| F1               | 6A Littlefuse                   |    |  |
| A1               | Arduino Nano with Header Pins   |               |                                                  |
| U5               |  Aviation Power ESC             |               |                                                             |
| M1 (Fan Driver)  |  3 Pin Terminal Block 5.08mm    |  193-0592     | https://uk.rs-online.com/web/p/pcb-terminal-blocks/1930592             |                                                             |
| L2 (Generator)  |  3 Pin Terminal Block 5.08mm    |  193-0592     | https://uk.rs-online.com/web/p/pcb-terminal-blocks/1930592             | 
| J1               | 2 Pin Terminal Block 5.08mm     |    1930564    |  https://uk.rs-online.com/web/p/pcb-terminal-blocks/1930564    | 
| J14, J15               | 4 Pin Terminal Block 2.54mm     |      |     |   
| M2, M3            | Pin headers 2.54mm             |                |   in stock                                                     |
| D12, D13, D14, D15, D16, D17, D18, D19 |  SM4001 Rectifier Diode |   |                                                                | 
| J9               |  8 Pin Terminal Block 2.54mm |                     |                                                                | 


## Jumper Settings

| ID    | Action   | Condition | Purpose |
|---    |---       |---        |---      |
| JP3   | Short    | Always    | 5V power to MCU        |
| JP5   | Short 2 & 3 | Always | Set I2c Addr for BME280 |
| JP7   |  Short   | Always   |  Enable Precision Rectifier       |
| JP8   |  Short   | Always   |  Enable Precision Rectifier (gnd)       |
| JP15  |  Short   | Always   |  Precision Rectifier Dummy Load (helps model power supply ripple)      |        |           |         |
|       |          |           |         |
|       |          |           |         |
|       |          |           |         |
|       |          |           |         |
|       |          |           |         |


## On Power Up:

- Ensure that *J8* reads 13v +/- 1v




All other jumpers remain in initial state
