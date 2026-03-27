/*
    Leeds University Rocketry Organisation - LURA
    Author Name: 
    Created on: 
    Description: 

    ---------------------------------------
    Some basis for this logic comes from the open source Betaflight lsm6dso driver.
*/

#include "LIS3MDL_driver.h"

float scale_factor = 0.0;
#pragma region Public

uint8_t LIS3MDL_init(SPI_TypeDef *spi)
{   
    //check the chip replies with correct ID
    uint8_t lis3mdl_chip_id;
    uint8_t send_data[1] = {LIS3MDL_WHO_AM_I_REG|0x80};
    //start SPI comms
    spi_enable_cs(spi, LIS3MDL_CS);
    delay_microseconds(1);
    spi_transmit_receive(spi, send_data, 1, 1, &lis3mdl_chip_id);
    delay_microseconds(1);
    spi_disable_cs(spi, LIS3MDL_CS);
    //end of spi comm

    if (lis3mdl_chip_id == LIS3MDL_CHIP_ID) {
        delay_microseconds(10); 
        LOG("LIS3MDL (Magnetometer) Initilized chip ID: %d\r\n", lis3mdl_chip_id);
        LIS3MDL_config(spi);     //configure settings
        delay_microseconds(10); //give delay after setting the settings

        return 0;
    } else {
        LOG("LIS3MDL (Magnetometer) wrong chip ID: %d\r\n", lis3mdl_chip_id);
        return 1;
    }
    //LOG("LIS3MDL Initilized\r\n");
    //printf("LIS3MDL Initilized!\r\n");
    //return 0;
}

void LIS3MDL_write_register(SPI_TypeDef *spi, uint8_t register_id, uint8_t value){
    uint8_t send_data[2] =  {register_id, value};
    uint32_t receive_data;
    spi_enable_cs(spi, LIS3MDL_CS);
    delay_microseconds(10);
    spi_transmit_receive(spi, &(send_data[0]), 1, 1, &receive_data);
    spi_transmit_receive(spi, &(send_data[1]), 1, 1, &receive_data);
    delay_microseconds(1);
    spi_disable_cs(spi, LIS3MDL_CS);
    delay_microseconds(1);
}

void LIS3MDL_MagreadXYZ(SPI_TypeDef* spi, LIS3MDL_data* mag){

    //x-axis
    spi_enable_cs(spi, LIS3MDL_CS);
    delay_ms(1);
    uint8_t x_values[2] = {0,0};
    LIS3MDL_read_buffer(spi, LIS3MDL_OUT_X_L, x_values, 2);
    //spi_disable_cs(spi, LIS3MDL_CS);
    int16_t x = ((uint16_t)x_values[1] << 8) | (uint16_t)x_values[0];

    // y-axis
    //spi_enable_cs(spi, LIS3MDL_CS);
    //delay_ms(1);
    uint8_t y_values[2] = {0,0};
    LIS3MDL_read_buffer(spi, LIS3MDL_OUT_Y_L, y_values, 2);
    //spi_disable_cs(spi, LIS3MDL_CS);
    int16_t y = ((uint16_t)y_values[1] << 8) | (uint16_t)y_values[0];

    // z-axis
    //spi_enable_cs(spi, LIS3MDL_CS);
    //delay_ms(1);
    uint8_t z_values[2] = {0,0};
    LIS3MDL_read_buffer(spi, LIS3MDL_OUT_Z_L, z_values, 2);
    spi_disable_cs(spi, LIS3MDL_CS);
    int16_t z = ((uint16_t)z_values[1] << 8) | (uint16_t)z_values[0];

    // uint8_t lis3mdl_rx_buf[6];
    // uint8_t send_data[1] =  {LIS3MDL_OUT_X_L | 0x80};   //first reg address

    // spi_enable_cs(spi, LIS3MDL_CS);
    // delay_microseconds(1);
    // spi_transmit_receive(spi, send_data, 1, 1, &(lis3mdl_rx_buf[0]));  //send read command and get first result
    
    // for (int i = 1; i < 6; i ++){
    //     send_data[1] += i;
    //     spi_transmit_receive(spi, send_data, 1, 1, &(lis3mdl_rx_buf[i]));
    //     delay_microseconds(1);
    // } 
    // delay_microseconds(1);
    // spi_disable_cs(spi, LIS3MDL_CS);

    
    //LOG("X=%d, Y=%d, Z=%d, Heading=%d\r\n", x, y, z, h);
    /*int16_t x = ((uint16_t)lis3mdl_rx_buf[1] << 8) | (uint16_t)lis3mdl_rx_buf[0];
    int16_t y = ((uint16_t)lis3mdl_rx_buf[3] << 8) | (uint16_t)lis3mdl_rx_buf[2];
    int16_t z = ((uint16_t)lis3mdl_rx_buf[5] << 8) | (uint16_t)lis3mdl_rx_buf[4];*/

    // int16_t x = LIS3MDL_read_buffer(spi, LIS3MDL_OUT_X_L);
    // int16_t y = LIS3MDL_read_buffer(spi, LIS3MDL_OUT_Y_L);
    // int16_t z = LIS3MDL_read_buffer(spi, LIS3MDL_OUT_Z_L);

    LOG("X=%d, Y=%d, Z=%d\r\n", x, y, z);
    int16_t true_x = x * scale_factor;
    int16_t true_y = y * scale_factor;
    int16_t true_z = z * scale_factor;

    int h = 0;
    /*if (true_y > 0){
        h = 90 - (atan(true_x/true_y)) * (180.0 / M_PI);
        h = -1 * (atan2(true_y, true_x) * 180) / M_PI;
    }
    else if (true_y < 0){
        h = 270 - (atan(true_x/true_y)) * (180.0 / M_PI);
    }
    else if (true_y == 0 && true_x < 0){
        h = 180;
    }
    else if (true_y == 0 && true_x > 0){
        h = 0;
    }*/
    //h = h + 1.18; //getting true heading from magnetic heading (Leeds delcination 1.18)
    //h = atan2(-true_x, true_y) * (180.0 / M_PI);
    h = (atan2(y, x) * 180) / M_PI;
    h = h + 0.233;
    if (h < 0) {
        h += 360.0; // Ensure heading is in the range [0, 360)
    }
    /*if (h > 360) {
        h -= 360.0; // Ensure heading is in the range [0, 360)
    }*/

    LOG("Heading: %d degrees\r\n", h);
    
    mag->heading = h;
    mag->mag_x = true_x;
    mag->mag_y = true_y;
    mag->mag_z = true_z;

    

    //return 0;
}

void LIS3MDL_set_4G(SPI_TypeDef *spi){
    // 4 gauss, normal mode, reset function disabled
    LIS3MDL_write_register(spi, LIS3MDL_CTRL_REG2, (LIS3MDL_MAGSENSOR_FS_4 | LIS3MDL_MAGSENSOR_REBOOT_DEFAULT | LIS3MDL_MAGSENSOR_RST_DEFAULT));
    scale_factor = LIS3MDL_MAG_SENSITIVITY_FOR_FS_4GA;
}

void LIS3MDL_set_8G(SPI_TypeDef *spi){
    // 8 gauss, normal mode, reset function disabled
    LIS3MDL_write_register(spi, LIS3MDL_CTRL_REG2, (LIS3MDL_MAGSENSOR_FS_8 | LIS3MDL_MAGSENSOR_REBOOT_DEFAULT | LIS3MDL_MAGSENSOR_RST_DEFAULT));
    scale_factor = LIS3MDL_MAG_SENSITIVITY_FOR_FS_8GA;
}

void LIS3MDL_set_12G(SPI_TypeDef *spi){
    // 12 gauss, normal mode, reset function disabled
    LIS3MDL_write_register(spi, LIS3MDL_CTRL_REG2, (LIS3MDL_MAGSENSOR_FS_12 | LIS3MDL_MAGSENSOR_REBOOT_DEFAULT | LIS3MDL_MAGSENSOR_RST_DEFAULT));
    scale_factor = LIS3MDL_MAG_SENSITIVITY_FOR_FS_12GA;
}

void LIS3MDL_set_16G(SPI_TypeDef *spi){
    // 16 gauss, normal mode, reset function disabled
    LIS3MDL_write_register(spi, LIS3MDL_CTRL_REG2, (LIS3MDL_MAGSENSOR_FS_16 | LIS3MDL_MAGSENSOR_REBOOT_DEFAULT | LIS3MDL_MAGSENSOR_RST_DEFAULT));
    scale_factor = LIS3MDL_MAG_SENSITIVITY_FOR_FS_16GA;
}

void LIS3MDL_get_scale(SPI_TypeDef *spi){
    uint8_t scale = 0;
    uint8_t send_data[1] = {(LIS3MDL_CTRL_REG2 | 0x80)};
    spi_transmit_receive(spi, send_data, 1, 1, &scale);
    scale = scale & 0x60;
    switch (scale)
    {
    case LIS3MDL_MAGSENSOR_FS_4:
        LOG("Magnetometer scale set to 4 gauss\r\n");
        break;
    case LIS3MDL_MAGSENSOR_FS_8:
        LOG("Magnetometer scale set to 8 gauss\r\n");
        break;
    case LIS3MDL_MAGSENSOR_FS_12:
        LOG("Magnetometer scale set to 12 gauss\r\n");
        break;
    case LIS3MDL_MAGSENSOR_FS_16:
        LOG("Magnetometer scale set to 16 gauss\r\n");
        break;
    default:
        LOG("Magnetometer scale set to unknown value\r\n");
        break;
    }
}
#pragma endregion Public

#pragma region Private
/*void LIS3MDL_write_register_bits(SPI_TypeDef *spi, uint8_t register_id, uint8_t mask, uint8_t value, uint32_t delayMs)
{
    uint8_t new_value = 0;
    spi_enable_cs(spi, LIS3MDL_CS);
    delay_microseconds(10);
    uint8_t send_data = register_id | 80;
    spi_transmit_receive(spi, &send_data, 1, 1, &new_value); //get current data
    delay_microseconds(1);
    spi_disable_cs(spi, LIS3MDL_CS);
    
    delay_microseconds(delayMs);
    new_value = (new_value & ~mask) | value;
    LSM6DS3_write_register(spi, register_id, new_value, delayMs);
    delay_microseconds(delayMs);
}

uint8_t LIS3MDL_read_register(SPI_TypeDef *spi, uint8_t register_id, uint8_t *values, int num_val){
    uint8_t data = 0;
    spi_enable_cs(spi, LIS3MDL_CS);
    delay_microseconds(10);
    data = spi_read_byte(spi); //get current data
    delay_microseconds(1);
    spi_disable_cs(spi, LIS3MDL_CS);

    return data;
}
*/
void LIS3MDL_read_register(SPI_TypeDef *spi, uint8_t register_id, uint8_t *values, int num_val)
{
    uint8_t address = register_id | 0x80;
    address = address | 0x40;
    spi_enable_cs(spi, LIS3MDL_CS);
    spi_transmit(spi, address);
    for(int i = 0; i < num_val; i++)
    {
        values[i] = spi_transmit(spi, 0x00);
    }
    spi_disable_cs(spi, LIS3MDL_CS);
}

void LIS3MDL_read_buffer(SPI_TypeDef *spi, uint8_t register_id, uint8_t *values, int num_val)
{
    uint8_t address = register_id | 0x80;
    address = address | 0x40;
    spi_enable_cs(spi, LIS3MDL_CS);
    spi_transmit(spi, address);
    for(int i = 0; i < num_val; i++)
    {
        values[i] = spi_transmit(spi, 0x00);
    }
    spi_disable_cs(spi, LIS3MDL_CS);
    
}

/*int16_t LIS3MDL_read_buffer(SPI_TypeDef *spi, uint8_t reg) {
    uint8_t low, high;
    reg = reg | 0x80; // Set MSB to 1 for read operation

    spi_enable_cs(spi, LIS3MDL_CS);
    spi_transmit(spi, reg);   // Send register address
    low = spi_transmit(spi, 0x00);  // Read low byte
    high = spi_transmit(spi, 0x00); // Read high byte
    spi_disable_cs(spi, LIS3MDL_CS);

    return (int16_t)((high << 8) | low); // Combine bytes into signed 16-bit value
}*/

void LIS3MDL_config(SPI_TypeDef *spi){
    // Reset the device (wait 100ms before continuing config)
    LIS3MDL_write_register(spi, LIS3MDL_CTRL_REG2, LIS3MDL_MAGSENSOR_RST_ENABLE);
    delay_ms(100);
    // Configure interrupt pin 1 for gyro data ready only
    //LSM6DS3_write_register(spi, LSM6DSO_REG_INT1_CTRL, LSM6DSO_VAL_INT1_CTRL, 1);

    // Disable interrupt pin 2
    //LSM6DS3_write_register(spi, LSM6DSO_REG_INT2_CTRL, LSM6DSO_VAL_INT2_CTRL, 1);

    // Configure the magnetometer
    // 4 gauss, normal mode, reset function disabled
    LIS3MDL_write_register(spi, LIS3MDL_CTRL_REG2, (LIS3MDL_MAGSENSOR_FS_4 | LIS3MDL_MAGSENSOR_REBOOT_DEFAULT | LIS3MDL_MAGSENSOR_RST_DEFAULT));
    scale_factor = LIS3MDL_MAG_SENSITIVITY_FOR_FS_4GA;

    // Configure the temperature sensor
    // enable temp sensor, low power mode, 5hz, fast odr disabled, self test disabled
    LIS3MDL_write_register(spi, LIS3MDL_CTRL_REG1, (LIS3MDL_TEMPSENSOR_DISABLE | LIS3MDL_OM_XY_LOWPOWER | LIS3MDL_MAG_DO_10_HZ | LIS3MDL_MAG_FAST_ODR_DISABLE | LIS3MDL_MAG_SELFTEST_DISABLE));

    // Configure control register 3
    // low power mode, SPI mode 4, continious mode
    LIS3MDL_write_register(spi, LIS3MDL_CTRL_REG3, (LIS3MDL_MAG_LP_DEFAULT | LIS3MDL_MAG_SIM_4 | LIS3MDL_MAG_MD_CONTINOUS));

    // Configure control register 4
    // low power mode, little endian
    LIS3MDL_write_register(spi, LIS3MDL_CTRL_REG4, (LIS3MDL_MAG_OMZ_DEFAULT | LIS3MDL_MAG_BLE_LSb));

    // Configure control register 5
    // disable I2C interface; enable gyro LPF1
    LIS3MDL_write_register(spi, LIS3MDL_CTRL_REG5, (LIS3MDL_MAG_FASTREAD_DEFAULT | LIS3MDL_BDU_CONTINOUS));
    return;
}

#pragma endregion Private