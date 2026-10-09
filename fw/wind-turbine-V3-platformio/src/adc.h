
#include <ADS1115_WE.h> // i2c ADC

#ifndef adc_h
#define adc_h

#define I2C_ADDRESS 0x48

class adc {
  public:
    adc(int i2cAddress = I2C_ADDRESS) : _adc{ADS1115_WE(i2cAddress)} {} // default constructor

    void setup_ADC();
    float readChannel(ADS1115_MUX channel);

  private:
    ADS1115_WE _adc;
};

#endif