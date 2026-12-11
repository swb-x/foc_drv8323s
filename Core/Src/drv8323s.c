#include "drv8323s.h"
#include <stdio.h>
#include "spi.h"


/* =============================DRV8323S APP ============================== */
/**
 * @brief  DRV8323 默认初始化（FOC常用配置，可按需修改）
 */
void DRV8323_Init(SPI_HandleTypeDef *hspi)
{
    // 先拉高管脚，确保CS初始状态正确
    DRV8323_CS_HIGH();
    HAL_Delay(1);
    DRV8323_ENABLE();
    HAL_Delay(1);

    // 1. 清除所有历史故障
    DRV8323_ClearFault(hspi);
    HAL_Delay(1);

    // 2. 驱动控制：6路独立PWM模式，开启全部保护
    uint16_t ctrl_val = DRV_CTRL_OTW_REP; 
    DRV8323_WriteReg(hspi, DRV_REG_CTRL, ctrl_val);

    // 3. 上管栅极驱动：拉60mA / 灌120mA，不锁定寄存器
    uint16_t gate_hs_val = DRV_GHS_IDRIVEP_60MA | DRV_GHS_IDRIVEN_120MA | DRV_GHS_LOCK_UNLOCK;
    DRV8323_WriteReg(hspi, DRV_REG_GATE_HS, gate_hs_val);

    // 4. 下管栅极驱动：拉60mA / 灌120mA，死区1000ns，关闭逐周期
    uint16_t gate_ls_val = DRV_GLS_IDRIVEP_60MA | DRV_GLS_IDRIVEN_120MA | DRV_GLS_TDRIVE_1000NS | DRV_GLS_CBC;
    DRV8323_WriteReg(hspi, DRV_REG_GATE_LS, gate_ls_val);

    // 5. 过流保护：100ns 死区、过流锁存、4µs 去抖、VDS=0.20V
    uint16_t ocp_val = DRV_OCP_MODE_LATCH | DRV_OCP_DEG_4US | DRV_OCP_VDS_0P20V | DRV_OCP_DEAD_TIME_100NS;
    DRV8323_WriteReg(hspi, DRV_REG_OCP, ocp_val);

    // 6. 电流采样：采样电阻模式，20倍增益，启用放大器
    uint16_t csa_val = DRV_CSA_GAIN_20V_V | DRV_CSA_VREF_DIV2;
    DRV8323_WriteReg(hspi, DRV_REG_CSA, csa_val);

    printf("DRV8323 Init Done!\r\n");
    HAL_Delay(10);


    // /* 检测drv初始化数据写入是否正确 */
    // for( u8 i = 0x02; i < 0x07; i++){
    //     uint16_t reg_val = DRV8323_ReadReg(hspi, i);
    //     HAL_Delay(10);
    //     printf("reg=%d, val=0x%04X\r\n", i, reg_val);
    // }
}

/* *****************************DRV8323S BSP ***************************** */

/**
 * @brief  DRV8323 SPI读寄存器
 * @param  hspi: SPI句柄
 * @param  reg_addr: 寄存器地址(0~6)
 * @retval 16位寄存器原始值
 */
uint16_t DRV8323_ReadReg(SPI_HandleTypeDef *hspi, uint8_t reg_addr)
{
    uint16_t tx_data;
    uint16_t rx_data = 0;

    // 组装读命令：bit15=1(读) + 4bit地址(左移11位) + 低11位填充0
    tx_data = (1U << 15) | ((reg_addr & 0x0F) << 11);

    DRV8323_CS_LOW();
    HAL_SPI_TransmitReceive(hspi, (uint8_t*)&tx_data, (uint8_t*)&rx_data, 1, 100);
    DRV8323_CS_HIGH();

    // 返回低11位有效数据，也可直接返回rx_data，掩码判断不影响
    return rx_data & 0x7FF;
}

/**
 * @brief  DRV8323 SPI写寄存器
 * @param  hspi: SPI句柄
 * @param  reg_addr: 寄存器地址(0~6)
 * @param  data: 11位待写入数据
 */
void DRV8323_WriteReg(SPI_HandleTypeDef *hspi, uint8_t reg_addr, uint16_t data)
{
    uint16_t tx_data;

    // 组装写命令：bit15=0(写) + 4bit地址(左移11位) + 11bit数据
    tx_data = ((reg_addr & 0x0F) << 11) | (data & 0x7FF);

    DRV8323_CS_LOW();
    HAL_SPI_Transmit(hspi, (uint8_t*)&tx_data, 1, 100);
    DRV8323_CS_HIGH();
}

/**
 * @brief  清除所有故障标志
 */
void DRV8323_ClearFault(SPI_HandleTypeDef *hspi)
{
    // 向控制寄存器CLR_FLT位写1，自动清零
    DRV8323_WriteReg(hspi, DRV_REG_CTRL, DRV_CTRL_CLR_FLT);
}



/**
 * @brief  读取并串口打印全部故障（调试用）
 */
void DRV8323_PrintAllFault(SPI_HandleTypeDef *hspi)
{
    uint16_t fault1 = DRV8323_ReadReg(hspi, DRV_REG_FAULT1);
    uint16_t fault2 = DRV8323_ReadReg(hspi, DRV_REG_FAULT2);


    if( fault1 || fault2 ){
        printf("=== DRV8323 fault status ===\r\n");
        
        // Fault register 1
        if(fault1 & DRV_F1_VDS_LC)  printf("[FAULT] Phase C low-side VDS overcurrent\r\n");
        if(fault1 & DRV_F1_VDS_HC)  printf("[FAULT] Phase C high-side VDS overcurrent\r\n");
        if(fault1 & DRV_F1_VDS_LB)  printf("[FAULT] Phase B low-side VDS overcurrent\r\n");
        if(fault1 & DRV_F1_VDS_HB)  printf("[FAULT] Phase B high-side VDS overcurrent\r\n");
        if(fault1 & DRV_F1_VDS_LA)  printf("[FAULT] Phase A low-side VDS overcurrent\r\n");
        if(fault1 & DRV_F1_VDS_HA)  printf("[FAULT] Phase A high-side VDS overcurrent\r\n");
        if(fault1 & DRV_F1_OTSD)    printf("[FAULT] Chip over-temperature shutdown\r\n");
        if(fault1 & DRV_F1_UVLO)    printf("[FAULT] Supply under-voltage lockout\r\n");
        if(fault1 & DRV_F1_GDF)     printf("[FAULT] Gate drive fault\r\n");
        if(fault1 & DRV_F1_VDS_OCP) printf("[STATUS] Global VDS overcurrent triggered\r\n");
        if(fault1 & DRV_F1_FAULT)   printf("[STATUS] FAULT pin asserted\r\n");
        
        // Fault register 2
        if(fault2 & DRV_F2_VGS_LC)  printf("[FAULT] Phase C low-side VGS fault\r\n");
        if(fault2 & DRV_F2_VGS_HC)  printf("[FAULT] Phase C high-side VGS fault\r\n");
        if(fault2 & DRV_F2_VGS_LB)  printf("[FAULT] Phase B low-side VGS fault\r\n");
        if(fault2 & DRV_F2_VGS_HB)  printf("[FAULT] Phase B high-side VGS fault\r\n");
        if(fault2 & DRV_F2_VGS_LA)  printf("[FAULT] Phase A low-side VGS fault\r\n");
        if(fault2 & DRV_F2_VGS_HA)  printf("[FAULT] Phase A high-side VGS fault\r\n");
        if(fault2 & DRV_F2_CPUV)    printf("[FAULT] Charge pump under-voltage\r\n");
        if(fault2 & DRV_F2_OTW)     printf("[WARNING] Chip over-temperature warning\r\n");
        if(fault2 & DRV_F2_SC_OC)   printf("[FAULT] Current sense amplifier overcurrent\r\n");
        if(fault2 & DRV_F2_SB_OCP)  printf("[FAULT] Shoot-through short overcurrent\r\n");
        
        printf("========================\r\n");
    }
}


