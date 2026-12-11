#ifndef DRV8323_H
#define DRV8323_H

#include "main.h"

// ===================== 引脚配置（根据你的硬件修改） =====================
/* main.h已经定义过了 */
// #define DRV8323_CS_Pin GPIO_PIN_4
// #define DRV8323_CS_GPIO_Port GPIOA
// #define DRV8323_ENABLE_Pin GPIO_PIN_4
// #define DRV8323_ENABLE_GPIO_Port GPIOC

// CS操作宏
#define DRV8323_CS_LOW()    HAL_GPIO_WritePin(DRV8323_CS_GPIO_Port, DRV8323_CS_Pin, GPIO_PIN_RESET)
#define DRV8323_CS_HIGH()   HAL_GPIO_WritePin(DRV8323_CS_GPIO_Port, DRV8323_CS_Pin, GPIO_PIN_SET)

#define DRV8323_ENABLE()    HAL_GPIO_WritePin(DRV8323_ENABLE_GPIO_Port, DRV8323_ENABLE_Pin, GPIO_PIN_SET)
#define DRV8323_DISABLE()   HAL_GPIO_WritePin(DRV8323_ENABLE_GPIO_Port, DRV8323_ENABLE_Pin, GPIO_PIN_RESET)

// ===================== 寄存器地址（4bit） =====================
#define DRV_REG_FAULT1      0x00    // 故障状态寄存器1（只读）
#define DRV_REG_FAULT2      0x01    // VGS状态寄存器2（只读）
#define DRV_REG_CTRL        0x02    // 驱动控制寄存器
#define DRV_REG_GATE_HS     0x03    // 上管栅极驱动寄存器
#define DRV_REG_GATE_LS     0x04    // 下管栅极驱动寄存器
#define DRV_REG_OCP         0x05    // 过流控制寄存器
#define DRV_REG_CSA         0x06    // 电流采样控制寄存器

// ===================== 寄存器0：Fault Status 1 位掩码 =====================
#define DRV_F1_VDS_LC       (1U << 0)    // C相下管 VDS过流
#define DRV_F1_VDS_HC       (1U << 1)    // C相上管 VDS过流
#define DRV_F1_VDS_LB       (1U << 2)    // B相下管 VDS过流
#define DRV_F1_VDS_HB       (1U << 3)    // B相上管 VDS过流
#define DRV_F1_VDS_LA       (1U << 4)    // A相下管 VDS过流
#define DRV_F1_VDS_HA       (1U << 5)    // A相上管 VDS过流
#define DRV_F1_OTSD         (1U << 6)    // 过热关断
#define DRV_F1_UVLO         (1U << 7)    // 电源欠压锁定
#define DRV_F1_GDF          (1U << 8)    // 栅极驱动故障
#define DRV_F1_VDS_OCP      (1U << 9)    // VDS全局过流
#define DRV_F1_FAULT        (1U << 10)   // 总故障标志

// ===================== 寄存器1：VGS Status 2 位掩码 =====================
#define DRV_F2_VGS_LC       (1U << 0)    // C相下管 VGS故障
#define DRV_F2_VGS_HC       (1U << 1)    // C相上管 VGS故障
#define DRV_F2_VGS_LB       (1U << 2)    // B相下管 VGS故障
#define DRV_F2_VGS_HB       (1U << 3)    // B相上管 VGS故障
#define DRV_F2_VGS_LA       (1U << 4)    // A相下管 VGS故障
#define DRV_F2_VGS_HA       (1U << 5)    // A相上管 VGS故障
#define DRV_F2_CPUV         (1U << 6)    // 电荷泵欠压
#define DRV_F2_OTW          (1U << 7)    // 过热预警
#define DRV_F2_SC_OC        (1U << 8)    // 电流采样放大器过流
#define DRV_F2_SB_OCP       (1U << 9)    // 直通短路过流

// ===================== 寄存器2：Driver Control 位掩码 =====================
#define DRV_CTRL_CLR_FLT    (1U << 0)    // 写1清除所有故障
#define DRV_CTRL_BRAKE      (1U << 1)    // 刹车控制
#define DRV_CTRL_COAST      (1U << 2)    // 滑行控制
#define DRV_CTRL_PWM_DIR    (1U << 3)    // 1PWM模式方向
#define DRV_CTRL_PWM_COM    (1U << 4)    // 1PWM模式换向
#define DRV_CTRL_PWM_MODE   (1U << 5)    // 0=6路PWM  1=3路PWM
#define DRV_CTRL_OTW_REP    (1U << 7)    // 过热预警上报到FAULT引脚
#define DRV_CTRL_DIS_GDF    (1U << 8)    // 禁用栅极故障保护
#define DRV_CTRL_DIS_CPUV   (1U << 9)    // 禁用电荷泵欠压保护

// ===================== 寄存器3：Gate Drive HS 位掩码 =====================
// 上管拉电流 IDRIVEP_HS（bit7~bit4）
#define DRV_GHS_IDRIVEP_10MA    (0x0 << 4)
#define DRV_GHS_IDRIVEP_30MA    (0x1 << 4)
#define DRV_GHS_IDRIVEP_60MA    (0x2 << 4)
#define DRV_GHS_IDRIVEP_80MA    (0x3 << 4)
#define DRV_GHS_IDRIVEP_120MA   (0x4 << 4)
#define DRV_GHS_IDRIVEP_140MA   (0x5 << 4)
#define DRV_GHS_IDRIVEP_170MA   (0x6 << 4)
#define DRV_GHS_IDRIVEP_190MA   (0x7 << 4)
#define DRV_GHS_IDRIVEP_260MA   (0x8 << 4)
#define DRV_GHS_IDRIVEP_330MA   (0x9 << 4)
#define DRV_GHS_IDRIVEP_370MA   (0xA << 4)
#define DRV_GHS_IDRIVEP_440MA   (0xB << 4)
#define DRV_GHS_IDRIVEP_570MA   (0xC << 4)
#define DRV_GHS_IDRIVEP_680MA   (0xD << 4)
#define DRV_GHS_IDRIVEP_820MA   (0xE << 4)
#define DRV_GHS_IDRIVEP_1000MA  (0xF << 4)
// 上管灌电流 IDRIVEN_HS（bit3~bit0）
#define DRV_GHS_IDRIVEN_20MA    (0x0 << 0)
#define DRV_GHS_IDRIVEN_60MA    (0x1 << 0)
#define DRV_GHS_IDRIVEN_120MA   (0x2 << 0)
#define DRV_GHS_IDRIVEN_160MA   (0x3 << 0)
#define DRV_GHS_IDRIVEN_240MA   (0x4 << 0)
#define DRV_GHS_IDRIVEN_280MA   (0x5 << 0)
#define DRV_GHS_IDRIVEN_340MA   (0x6 << 0)
#define DRV_GHS_IDRIVEN_380MA   (0x7 << 0)
#define DRV_GHS_IDRIVEN_520MA   (0x8 << 0)
#define DRV_GHS_IDRIVEN_660MA   (0x9 << 0)
#define DRV_GHS_IDRIVEN_740MA   (0xA << 0)
#define DRV_GHS_IDRIVEN_880MA   (0xB << 0)
#define DRV_GHS_IDRIVEN_1140MA  (0xC << 0)
#define DRV_GHS_IDRIVEN_1360MA  (0xD << 0)
#define DRV_GHS_IDRIVEN_1640MA  (0xE << 0)
#define DRV_GHS_IDRIVEN_2000MA  (0xF << 0)
// 寄存器锁定 LOCK（bit10~bit8）
#define DRV_GHS_LOCK_UNLOCK     (0x3 << 8)
#define DRV_GHS_LOCK_LOCK       (0x6 << 8)

// ===================== 寄存器4：Gate Drive LS 位掩码 =====================
// 下管灌电流 IDRIVEN_LS（bit3~bit0）
#define DRV_GLS_IDRIVEN_20MA    (0x0 << 0)
#define DRV_GLS_IDRIVEN_60MA    (0x1 << 0)
#define DRV_GLS_IDRIVEN_120MA   (0x2 << 0)
#define DRV_GLS_IDRIVEN_160MA   (0x3 << 0)
#define DRV_GLS_IDRIVEN_240MA   (0x4 << 0)
#define DRV_GLS_IDRIVEN_280MA   (0x5 << 0)
#define DRV_GLS_IDRIVEN_340MA   (0x6 << 0)
#define DRV_GLS_IDRIVEN_380MA   (0x7 << 0)
#define DRV_GLS_IDRIVEN_520MA   (0x8 << 0)
#define DRV_GLS_IDRIVEN_660MA   (0x9 << 0)
#define DRV_GLS_IDRIVEN_740MA   (0xA << 0)
#define DRV_GLS_IDRIVEN_880MA   (0xB << 0)
#define DRV_GLS_IDRIVEN_1140MA  (0xC << 0)
#define DRV_GLS_IDRIVEN_1360MA  (0xD << 0)
#define DRV_GLS_IDRIVEN_1640MA  (0xE << 0)
#define DRV_GLS_IDRIVEN_2000MA  (0xF << 0)
// 下管拉电流 IDRIVEP_LS（bit7~bit4）
#define DRV_GLS_IDRIVEP_10MA    (0x0 << 4)
#define DRV_GLS_IDRIVEP_30MA    (0x1 << 4)
#define DRV_GLS_IDRIVEP_60MA    (0x2 << 4)
#define DRV_GLS_IDRIVEP_80MA    (0x3 << 4)
#define DRV_GLS_IDRIVEP_120MA   (0x4 << 4)
#define DRV_GLS_IDRIVEP_140MA   (0x5 << 4)
#define DRV_GLS_IDRIVEP_170MA   (0x6 << 4)
#define DRV_GLS_IDRIVEP_190MA   (0x7 << 4)
#define DRV_GLS_IDRIVEP_260MA   (0x8 << 4)
#define DRV_GLS_IDRIVEP_330MA   (0x9 << 4)
#define DRV_GLS_IDRIVEP_370MA   (0xA << 4)
#define DRV_GLS_IDRIVEP_440MA   (0xB << 4)
#define DRV_GLS_IDRIVEP_570MA   (0xC << 4)
#define DRV_GLS_IDRIVEP_680MA   (0xD << 4)
#define DRV_GLS_IDRIVEP_820MA   (0xE << 4)
#define DRV_GLS_IDRIVEP_1000MA  (0xF << 4)
// 死区时间 TDRIVE（bit9~bit8）
#define DRV_GLS_TDRIVE_500NS    (0x0 << 8)
#define DRV_GLS_TDRIVE_1000NS   (0x1 << 8)
#define DRV_GLS_TDRIVE_2000NS   (0x2 << 8)
#define DRV_GLS_TDRIVE_4000NS   (0x3 << 8)
// 逐周期过流 CBC
#define DRV_GLS_CBC             (1U << 10)

// ===================== 寄存器5：OCP Control 位掩码 =====================
// VDS过流阈值 VDS_LVL（bit3~bit0）
#define DRV_OCP_VDS_0P06V       (0x0 << 0)
#define DRV_OCP_VDS_0P13V       (0x1 << 0)
#define DRV_OCP_VDS_0P20V       (0x2 << 0)
#define DRV_OCP_VDS_0P26V       (0x3 << 0)
#define DRV_OCP_VDS_0P31V       (0x4 << 0)
#define DRV_OCP_VDS_0P45V       (0x5 << 0)
#define DRV_OCP_VDS_0P53V       (0x6 << 0)
#define DRV_OCP_VDS_0P60V       (0x7 << 0)
#define DRV_OCP_VDS_0P68V       (0x8 << 0)
#define DRV_OCP_VDS_0P75V       (0x9 << 0)
#define DRV_OCP_VDS_0P94V       (0xA << 0)
#define DRV_OCP_VDS_1P13V       (0xB << 0)
#define DRV_OCP_VDS_1P30V       (0xC << 0)
#define DRV_OCP_VDS_1P50V       (0xD << 0)
#define DRV_OCP_VDS_1P70V       (0xE << 0)
#define DRV_OCP_VDS_1P88V       (0xF << 0)
// 过流消隐时间 OCP_DEG（bit5~bit4）
#define DRV_OCP_DEG_2US         (0x0 << 4)
#define DRV_OCP_DEG_4US         (0x1 << 4)
#define DRV_OCP_DEG_6US         (0x2 << 4)
#define DRV_OCP_DEG_8US         (0x3 << 4)
// 过流保护模式 OCP_MODE（bit7~bit6）
#define DRV_OCP_MODE_LATCH      (0x0 << 6)   // 锁存故障，需手动清除
#define DRV_OCP_MODE_CBC        (0x1 << 6)   // 逐周期限流
#define DRV_OCP_MODE_REPORT     (0x2 << 6)   // 仅上报不动作
#define DRV_OCP_MODE_DISABLE    (0x3 << 6)   // 禁用过流保护
// 死区时间设置 DEAD_TIME（bit9~bit8）
#define DRV_OCP_DEAD_TIME_50NS    (0x0 << 8)
#define DRV_OCP_DEAD_TIME_100NS   (0x1 << 8)
#define DRV_OCP_DEAD_TIME_200NS   (0x2 << 8)
#define DRV_OCP_DEAD_TIME_400NS   (0x3 << 8)
// 过流重试时间 TRETRY
#define DRV_OCP_TRETRY_4MS        (0x0 << 10)
#define DRV_OCP_TRETRY_50US       (0x1 << 10)


// ===================== 寄存器6：CSA Control 位掩码 =====================
// CSA_FET     bit10
#define DRV_CSA_FET              (1U << 10)    // 1=MOS内阻采样(SHx输入), 0=采样电阻SPx输入
// VREF_DIV    bit9
#define DRV_CSA_VREF_DIV1        (0U << 9)     // 1=VREF 单向差分采样
#define DRV_CSA_VREF_DIV2        (1U << 9)     // 1=VREF/2 双向差分采样
// LS_REF      bit8
#define DRV_CSA_LS_REF           (1U << 8)     // 1=SHx到SNx测VDS; 0=SHx到SPx测VDS
// CSA_GAIN    bit7~bit6
#define DRV_CSA_GAIN_5V_V        (0x0U << 6)
#define DRV_CSA_GAIN_10V_V       (0x1U << 6)
#define DRV_CSA_GAIN_20V_V       (0x2U << 6)
#define DRV_CSA_GAIN_40V_V       (0x3U << 6)
// DIS_SEN     bit5
#define DRV_CSA_DIS_SEN          (1U << 5)     // 1=禁用SEN过流故障
// CSA_CAL_A   bit4
#define DRV_CSA_CAL_A            (1U << 4)     // A相失调校准短接
// CSA_CAL_B   bit3
#define DRV_CSA_CAL_B            (1U << 3)     // B相失调校准短接
// CSA_CAL_C   bit2
#define DRV_CSA_CAL_C            (1U << 2)     // C相失调校准短接
// SEN_LVL     bit1~bit0
#define DRV_CSA_SEN_0P25V        (0x0U << 0)
#define DRV_CSA_SEN_0P5V         (0x1U << 0)
#define DRV_CSA_SEN_0P75V        (0x2U << 0)
#define DRV_CSA_SEN_1P0V         (0x3U << 0)

// ===================== 函数声明 =====================
uint16_t DRV8323_ReadReg(SPI_HandleTypeDef *hspi, uint8_t reg_addr);
void DRV8323_WriteReg(SPI_HandleTypeDef *hspi, uint8_t reg_addr, uint16_t data);
void DRV8323_ClearFault(SPI_HandleTypeDef *hspi);
void DRV8323_Init(SPI_HandleTypeDef *hspi);
void DRV8323_PrintAllFault(SPI_HandleTypeDef *hspi);
void Drv8323_Init(void);


#endif
