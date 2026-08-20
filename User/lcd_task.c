#include "main.h"
#include "gpio.h"
#include "FreeRTOS.h"
#include "task.h"
#include "lcd_task.h"
#include "semphr.h"

static SemaphoreHandle_t xLcdSemaphoreForDMA ; // Semaphore for LCD access

static void Backlightcontrol(uint8_t state);
static void ReSet(void);
static void SendCommand(uint8_t command);
static void SendData(uint8_t *pdata, uint16_t size);
static void SetRowRange(uint16_t start, uint16_t end);
static void SetColRange(uint16_t start, uint16_t end);
static void ShowImageData(uint16_t *pdata, uint16_t size);
static void ShowImage1(void);
static void ShowImage2(void);

void lcd_task_Init(void)
{
    xLcdSemaphoreForDMA = xSemaphoreCreateBinary();
    // ---------- 硬件初始化 ----------
    Backlightcontrol(1);      // 开背光
    ReSet();                  // 复位 LCD

    // ---------- 基本初始化命令 ----------
    // SendCommand(0x11);        // 退出睡眠
    // HAL_Delay(125);

    // SendCommand(0x3A);        // 设置像素格式
    // uint8_t data = 0x55;      // 0x55 = 16-bit RGB565
    // SendData(&data, 1);

    // SendCommand(0x29);        // 开启显示

    // // ---------- 设置行列范围（全屏 240x320） ----------
    // // 列范围：0 ~ 239 (0x00EF)
    // SendCommand(0x2A);
    // uint8_t colRange[4] = {0x00, 0x00, 0x00, 0xEF}; // 起始高/低，结束高/低
    // SendData(colRange, 4);

    // // 行范围：0 ~ 319 (0x013F)
    // SendCommand(0x2B);
    // uint8_t rowRange[4] = {0x00, 0x00, 0x01, 0x3F}; // 起始高/低，结束高/低
    // SendData(rowRange, 4);

    // ---------- 发送全屏像素数据（上半红，下半绿） ----------
    // SendCommand(0x2C);        // 写内存命令

    // const uint16_t width  = 240;
    // const uint16_t height = 320;
    // const uint16_t half   = height / 2;   // 上半 160 行

    // // 逐行发送，每行 width 个像素，每个像素 2 字节（高字节在前）
    // for (uint16_t row = 0; row < height; row++) {
    //     uint16_t color = (row < half) ? 0xF800 : 0x07E0;   // 红 / 绿
    //     // 将该行的每个像素发送出去
    //     for (uint16_t col = 0; col < width; col++) {
    //         // 注意：发送时先发高字节，再发低字节
    //         uint8_t pixelBytes[2];
    //         pixelBytes[0] = (color >> 8) & 0xFF;   // 高字节
    //         pixelBytes[1] = color & 0xFF;          // 低字节
    //         SendData(pixelBytes, 2);               // 发送这个像素
    //     }
    // }

}
void vLcdTask(void *pvParameters)
{   

    // ---------- 基本初始化命令 ----------
    SendCommand(0x11);        // 退出睡眠
    HAL_Delay(125);

    SendCommand(0x3A);        // 设置像素格式
    uint8_t data = 0x55;      // 0x55 = 16-bit RGB565
    SendData(&data, 1);

    SendCommand(0x29);        // 开启显示

    for(;;)
    {
        ShowImage1();
        vTaskDelay(pdMS_TO_TICKS(1000)); // 延时 1 秒
        ShowImage2();
       vTaskDelay(pdMS_TO_TICKS(1000)); // 延时 1 秒
    }
}

static void Backlightcontrol(uint8_t state)
{
    if (state)
    {
        HAL_GPIO_WritePin(LCD_BL_GPIO_Port, LCD_BL_Pin, GPIO_PIN_SET); // Turn on backlight
    }
    else
    {
        HAL_GPIO_WritePin(LCD_BL_GPIO_Port, LCD_BL_Pin, GPIO_PIN_RESET); // Turn off backlight
    }
}


static void ReSet(void)
{
    HAL_GPIO_WritePin(LCD_RESET_GPIO_Port, LCD_RESET_Pin, GPIO_PIN_RESET); // Reset LCD
    HAL_Delay(1); // Wait for 1ms
    HAL_GPIO_WritePin(LCD_RESET_GPIO_Port, LCD_RESET_Pin, GPIO_PIN_SET); // Release reset
    HAL_Delay(5); // Wait for 1ms
}

static void SendCommand(uint8_t command)
{
    extern SPI_HandleTypeDef hspi2; // Declare the SPI handle for SPI2

    HAL_GPIO_WritePin(LCD_A0_GPIO_Port, LCD_A0_Pin, GPIO_PIN_RESET); // Set A0 to command mode
    HAL_GPIO_WritePin(LCD_CS_GPIO_Port, LCD_CS_Pin, GPIO_PIN_RESET); // Select the LCD
    HAL_SPI_Transmit(&hspi2, &command, 1, HAL_MAX_DELAY); // Send command via SPI
    HAL_GPIO_WritePin(LCD_CS_GPIO_Port, LCD_CS_Pin, GPIO_PIN_SET); // Deselect the LCD
}

static void SendData(uint8_t *pdata, uint16_t size)
{
    extern SPI_HandleTypeDef hspi2; // Declare the SPI handle for SPI2

    HAL_GPIO_WritePin(LCD_A0_GPIO_Port, LCD_A0_Pin, GPIO_PIN_SET); // Set A0 to data mode
    HAL_GPIO_WritePin(LCD_CS_GPIO_Port, LCD_CS_Pin, GPIO_PIN_RESET); // Select the LCD
    //HAL_SPI_Transmit(&hspi2, pdata, size, HAL_MAX_DELAY); // Send data via SPI
    HAL_SPI_Transmit_DMA(&hspi2, pdata, size); // Send data via SPI using DMA
    // Wait for DMA transfer to complete
    if (xLcdSemaphoreForDMA != NULL) {
        // Wait indefinitely for the semaphore to be given by the DMA transfer complete callback
        xSemaphoreTake(xLcdSemaphoreForDMA, portMAX_DELAY);
    }
    HAL_GPIO_WritePin(LCD_CS_GPIO_Port, LCD_CS_Pin, GPIO_PIN_SET); // Deselect the LCD
}

void HAL_SPI_TxCpltCallback(SPI_HandleTypeDef *hspi)
{
    // Check if the SPI instance is the one used for the LCD
    if (hspi->Instance == SPI2) {
        // Give the semaphore to unblock the task waiting for DMA transfer completion
        BaseType_t xHigherPriorityTaskWoken = pdFALSE;
        xSemaphoreGiveFromISR(xLcdSemaphoreForDMA, &xHigherPriorityTaskWoken);
        portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
    }
}

static void SetRowRange(uint16_t start, uint16_t end)
{
    SendCommand(0x2B); // Set row address command
    uint8_t rowRange[4] = {
        (start >> 8) & 0xFF, start & 0xFF, // Start row high byte, low byte
        (end >> 8) & 0xFF, end & 0xFF      // End row high byte, low byte
    };
    SendData(rowRange, 4); // Send the row range data
}

static void SetColRange(uint16_t start, uint16_t end)
{
    SendCommand(0x2A); // Set column address command
    uint8_t colRange[4] = {
        (start >> 8) & 0xFF, start & 0xFF, // Start column high byte, low byte
        (end >> 8) & 0xFF, end & 0xFF      // End column high byte, low byte
    };
    SendData(colRange, 4); // Send the column range data
}

static void ShowImageData(uint16_t *pdata, uint16_t size)
{
    SendCommand(0x2C); // Write memory command
    // Send the pixel data
    for (uint16_t i = 0; i < size; i++) {
        uint8_t pixelBytes[2];
        pixelBytes[0] = (pdata[i] >> 8) & 0xFF; // High byte
        pixelBytes[1] = pdata[i] & 0xFF;        // Low byte
        SendData(pixelBytes, 2);                // Send this pixel
    }
}

#include "image1.h" // Include the header file containing image1 data
static void ShowImage1(void)
{
    SetColRange(60, 179); // Set column range for full width
    SetRowRange(80, 239); // Set row range for top half
    ShowImageData((uint16_t *)image1, sizeof(image1) / 2); // Show image1 data

}
#include "image2.h" // Include the header file containing image2 data
static void ShowImage2(void)
{
    SetColRange(60, 179); // Set column range for full width
    SetRowRange(80, 239); // Set row range for top half
    ShowImageData((uint16_t *)image2, sizeof(image2) / 2); // Show image2 data

}