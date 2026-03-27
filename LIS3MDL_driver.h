#ifndef LIS3MDL_DRIVER_H
#define LIS3MDL_DRIVER_H

#include "HAL/mcu.h"
#include "debug.h"
#include <math.h>

#pragma region Registers
#define LIS3MDL_CS              1                  //SPI = 1
#define LIS3MDL_CHIP_ID         ((uint8_t)0x3D)    //Device identification

#define LIS3MDL_WHO_AM_I_EXP 		0b00111101

//#define LIS3MDL_INT_PIN PIN('B', 9)

//https://github.com/STMicroelectronics/stm32-lis3mdl/blob/main/lis3mdl.h

//Register Address
#define LIS3MDL_WHO_AM_I_REG            0x0F
#define LIS3MDL_CTRL_REG1               0x20     // temperature sensor control
#define LIS3MDL_CTRL_REG2               0x21     // magnetometer control
#define LIS3MDL_CTRL_REG3               0x22     // control register 3
#define LIS3MDL_CTRL_REG4               0x23     // control register 4
#define LIS3MDL_CTRL_REG5               0x24     // control register 5
#define LIS3MDL_STATUS_REG              0x27
#define LIS3MDL_OUT_X_L                 0x28     // magnetometer x-output
#define LIS3MDL_OUT_X_H                 0x29     // magnetometer x-output
#define LIS3MDL_OUT_Y_L                 0x2A     // magnetometer y-output
#define LIS3MDL_OUT_Y_H                 0x2B     // magnetometer y-output
#define LIS3MDL_OUT_Z_L                 0x2C     // magnetometer z-output
#define LIS3MDL_OUT_Z_H                 0x2D     // magnetometer z-output 
#define LIS3MDL_TEMP_OUT_L              0x2E     // temperature output
#define LIS3MDL_TEMP_OUT_H              0x2F     // temperature output
#define LIS3MDL_MAG_INT_CFG             0x30
#define LIS3MDL_MAG_INT_SRC             0x31
#define LIS3MDL_MAG_INT_THS_L           0x32
#define LIS3MDL_MAG_INT_THS_H           0x33

//Register Configuration
#define LIS3MDL_TEMPSENSOR_ENABLE       0x80    //LIS3MDL_CTRL_REG1
#define LIS3MDL_TEMPSENSOR_DISABLE      0x00    //LIS3MDL_CTRL_REG1
#define LIS3MDL_OM_XY_LOWPOWER          0x00    //LIS3MDL_CTRL_REG1 disables temp sensor OM
#define LIS3MDL_OM_XY_MEDIUM            0x20    //LIS3MDL_CTRL_REG1 disables temp sensor OM
#define LIS3MDL_OM_XY_HIGH              0x40    //LIS3MDL_CTRL_REG1 disables temp sensor OM
#define LIS3MDL_OM_XY_ULTRAHIGH         0x60    //LIS3MDL_CTRL_REG1 disables temp sensor OM
#define LIS3MDL_MAG_DO_0_625_HZ        0x00    //LIS3MDL_CTRL_REG1 disables temp sensor DO
#define LIS3MDL_MAG_DO_1_25_HZ         0x04    //LIS3MDL_CTRL_REG1 disables temp sensor DO
#define LIS3MDL_MAG_DO_2_5_HZ          0x08    //LIS3MDL_CTRL_REG1 disables temp sensor DO
#define LIS3MDL_MAG_DO_5_0_HZ          0x0C    //LIS3MDL_CTRL_REG1 disables temp sensor DO
#define LIS3MDL_MAG_DO_10_HZ           0x10    //LIS3MDL_CTRL_REG1 disables temp sensor DO
#define LIS3MDL_MAG_DO_20_HZ           0x14    //LIS3MDL_CTRL_REG1 disables temp sensor DO
#define LIS3MDL_MAG_DO_40_HZ           0x18    //LIS3MDL_CTRL_REG1 disables temp sensor DO
#define LIS3MDL_MAG_DO_80_HZ           0x1C    //LIS3MDL_CTRL_REG1 disables temp sensor DO
#define LIS3MDL_MAG_FAST_ODR_DISABLE   0x00    //LIS3MDL_CTRL_REG1 disables temp sensor FAST_ODR
#define LIS3MDL_MAG_FAST_ODR_ENABLE    0x02    //LIS3MDL_CTRL_REG1 disables temp sensor FAST_ODR
#define LIS3MDL_MAG_SELFTEST_DISABLE    0x00    //LIS3MDL_CTRL_REG1 disables temp sensor ST    
#define LIS3MDL_MAG_SELFTEST_ENABLE     0x01    //LIS3MDL_CTRL_REG1 disables temp sensor ST

#define LIS3MDL_MAGSENSOR_FS_4                 0x00    //LIS3MDL_CTRL_REG2 FS
#define LIS3MDL_MAGSENSOR_FS_8                 0x20    //LIS3MDL_CTRL_REG2 FS
#define LIS3MDL_MAGSENSOR_FS_12                0x40    //LIS3MDL_CTRL_REG2 FS
#define LIS3MDL_MAGSENSOR_FS_16                0x60    //LIS3MDL_CTRL_REG2 FS
#define LIS3MDL_MAGSENSOR_REBOOT_DEFAULT       0x00    //LIS3MDL_CTRL_REG2 REBOOT
#define LIS3MDL_MAGSENSOR_REBOOT_ENABLE        0x08    //LIS3MDL_CTRL_REG2 REBOOT
#define LIS3MDL_MAGSENSOR_RST_DEFAULT          0x00    //LIS3MDL_CTRL_REG2 SOFT_RST
#define LIS3MDL_MAGSENSOR_RST_ENABLE           0x04    //LIS3MDL_CTRL_REG2 SOFT_RST

#define LIS3MDL_MAG_LP_DEFAULT          0x00    //LIS3MDL_CTRL_REG3 LP
#define LIS3MDL_MAG_LP_MODE             0x20    //LIS3MDL_CTRL_REG3 LP
#define LIS3MDL_MAG_SIM_4               0x00    //LIS3MDL_CTRL_REG3 SIM
#define LIS3MDL_MAG_SIM_3               0x04    //LIS3MDL_CTRL_REG3 SIM
#define LIS3MDL_MAG_MD_DEFAULT          0x03    //LIS3MDL_CTRL_REG3 MD
#define LIS3MDL_MAG_MD_CONTINOUS        0x00    //LIS3MDL_CTRL_REG3 MD
#define LIS3MDL_MAG_MD_SINGLE           0x01    //LIS3MDL_CTRL_REG3 MD
#define LIS3MDL_MAG_MD_POWERDOWN1       0x02    //LIS3MDL_CTRL_REG3 MD
#define LIS3MDL_MAG_MD_POWERDOWN2       0x03    //LIS3MDL_CTRL_REG3 MD

#define LIS3MDL_MAG_OMZ_DEFAULT         0x00    //LIS3MDL_CTRL_REG4 OMZ
#define LIS3MDL_MAG_OMZ_LOW             0x00    //LIS3MDL_CTRL_REG4 OMZ
#define LIS3MDL_MAG_OMZ_MEDIUM          0x04    //LIS3MDL_CTRL_REG4 OMZ
#define LIS3MDL_MAG_OMZ_HIGH            0x08    //LIS3MDL_CTRL_REG4 OMZ
#define LIS3MDL_MAG_OMZ_ULTRAHIGH       0x0C    //LIS3MDL_CTRL_REG4 OMZ
#define LIS3MDL_MAG_BLE_LSb             0x00    //LIS3MDL_CTRL_REG4 BLE
#define LIS3MDL_MAG_BLE_MSb             0x02    //LIS3MDL_CTRL_REG4 BLE

#define LIS3MDL_MAG_FASTREAD_DEFAULT    0x00    //LIS3MDL_CTRL_REG5 FASTREAD
#define LIS3MDL_MAG_FASTREAD_ENABLED    0x80    //LIS3MDL_CTRL_REG5 FASTREAD
#define LIS3MDL_BDU_CONTINOUS           0x00    //LIS3MDL_CTRL_REG5 FASTREAD
#define LIS3MDL_BDU_MSb_LSb             0x40    //LIS3MDL_CTRL_REG5 FASTREAD

#define LIS3MDL_MAG_SENSITIVITY_FOR_FS_4GA   ((float)0.14f)  //Sensitivity value for 4 gauss full scale  [mgauss/LSB]
#define LIS3MDL_MAG_SENSITIVITY_FOR_FS_8GA   ((float)0.29f)  //Sensitivity value for 8 gauss full scale  [mgauss/LSB]
#define LIS3MDL_MAG_SENSITIVITY_FOR_FS_12GA  ((float)0.43f)  //Sensitivity value for 12 gauss full scale [mgauss/LSB]
#define LIS3MDL_MAG_SENSITIVITY_FOR_FS_16GA  ((float)0.58f)  //Sensitivity value for 16 gauss full scale [mgauss/LSB]


#pragma endregion Macros

#pragma region  LIS3MDL_data

typedef struct LIS3MDL_data
{
    int16_t mag_x;
    int16_t mag_y;
    int16_t mag_z;
    int16_t heading;
} LIS3MDL_data;

#pragma endregion LIS3MDL_data

#pragma region  Define Functions
uint8_t LIS3MDL_init(SPI_TypeDef* spi);
void LIS3MDL_config(SPI_TypeDef *spi);
void LIS3MDL_MagreadXYZ(SPI_TypeDef* spi, LIS3MDL_data* mag);
void LIS3MDL_write_register(SPI_TypeDef *spi, uint8_t register_id, uint8_t value);
void LIS3MDL_write_register_bits(SPI_TypeDef *spi, uint8_t register_id, uint8_t mask, uint8_t value, uint32_t delayMs);
void LIS3MDL_read_register(SPI_TypeDef *spi, uint8_t register_id, uint8_t *values, int num_val);
void LIS3MDL_read_buffer(SPI_TypeDef *spi, uint8_t register_id, uint8_t *values, int num_val);
//int16_t LIS3MDL_read_buffer(SPI_TypeDef *spi, uint8_t register_id);
void LIS3MDL_set_4G(SPI_TypeDef *spi);
void LIS3MDL_set_8G(SPI_TypeDef *spi);
void LIS3MDL_set_12G(SPI_TypeDef *spi);
void LIS3MDL_set_16G(SPI_TypeDef *spi);
void LIS3MDL_get_scale(SPI_TypeDef *spi);

extern float scale_factor;

#pragma endregion  Define Functions


#endif // LIS3MDL_DRIVER_H