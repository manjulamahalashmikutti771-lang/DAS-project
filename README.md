# ARM7 LPC2129 – DAS Project

Separate source files extracted from the supplied `vector project.pdf`.

## Files
- `main.c` – application main program
- `header.h` – function declarations
- `delay.c` – delay functions
- `uart0_driv.c` – UART0 driver
- `adc_driv.c` – ADC driver
- `spi_driv.c` – SPI0 driver
- `spi_mcp3204.c` – MCP3204 ADC interface
- `i2c_driv.c` – I2C driver
- `rtc.c` – RTC functions
- `timer_intr.c` – Timer1 interrupt functions
- `lcd_driv.c` – LCD driver

Note: These files are separated from the PDF; they have not been hardware-tested or comprehensively corrected. Check function declarations and names before building. In particular, the PDF uses `i2c_receiev` in the implementation/RTC but declares `i2c_receive` in `header.h`.
