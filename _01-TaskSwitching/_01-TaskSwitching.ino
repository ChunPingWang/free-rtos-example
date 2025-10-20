/***************************************************************************************************
                            ExploreEmbedded Copyright Notice    
****************************************************************************************************
 * File:   01-TaskSwitching
 * Version: 15.0
 * Author: ExploreEmbedded
 * Website: http://www.exploreembedded.com/wiki
 * Description: File contains the free rtos example to demonstarte the task switching.

This code has been developed and tested on ExploreEmbedded boards.  
We strongly believe that the library works on any of development boards for respective controllers. 
Check this link http://www.exploreembedded.com/wiki for awesome tutorials on 8051,PIC,AVR,ARM,Robotics,RTOS,IOT.
ExploreEmbedded invests substantial time and effort developing open source HW and SW tools, to support consider 
buying the ExploreEmbedded boards.
 
The ExploreEmbedded libraries and examples are licensed under the terms of the new-bsd license(two-clause bsd license).
See also: http://www.opensource.org/licenses/bsd-license.php

EXPLOREEMBEDDED DISCLAIMS ANY KIND OF HARDWARE FAILURE RESULTING OUT OF USAGE OF LIBRARIES, DIRECTLY OR
INDIRECTLY. FILES MAY BE SUBJECT TO CHANGE WITHOUT PRIOR NOTICE. THE REVISION HISTORY CONTAINS THE INFORMATION 
RELATED TO UPDATES.
 

Permission to use, copy, modify, and distribute this software and its documentation for any purpose
and without fee is hereby granted, provided that this copyright notices appear in all copies 
and that both those copyright notices and this permission notice appear in supporting documentation.
**************************************************************************************************/


// 引入 Arduino FreeRTOS 函式庫，提供多任務功能
#include <Arduino_FreeRTOS.h>


// 初始化設定，只會執行一次
void setup()
{
  // 啟動序列埠，設定鮑率為 9600
  Serial.begin(9600);
  Serial.println(F("In Setup function")); // 印出初始化訊息

  /*
   * 建立三個任務：
   * MyTask1：優先權 1
   * MyTask2：優先權 2
   * MyIdleTask：優先權 0（最低，當其他任務都在等待時執行）
   *
   * xTaskCreate(任務函式, 任務名稱, 堆疊大小, 傳遞參數, 優先權, 任務控制代碼)
   */
  xTaskCreate(MyTask1, "Task1", 100, NULL, 1, NULL); // 建立 Task1
  xTaskCreate(MyTask2, "Task2", 100, NULL, 2, NULL); // 建立 Task2
  xTaskCreate(MyIdleTask, "IdleTask", 100, NULL, 0, NULL); // 建立 IdleTask
}



// 主循環函式，FreeRTOS 會接管控制權，這裡不需執行任何動作
void loop()
{
  // 不需撰寫內容
}



// 任務 1，優先權 1
// 會持續印出 "Task1"，每 100ms 執行一次
static void MyTask1(void* pvParameters)
{
  while(1) // 無窮迴圈，任務會一直執行
  {
    Serial.println(F("Task1")); // 印出 Task1
    vTaskDelay(100/portTICK_PERIOD_MS); // 延遲 100 毫秒，讓出 CPU 給其他任務
  }
}



// 任務 2，優先權 2
// 會持續印出 "Task2"，每 150ms 執行一次
static void MyTask2(void* pvParameters)
{
  while(1) // 無窮迴圈，任務會一直執行
  {    
    Serial.println(F("Task2")); // 印出 Task2
    vTaskDelay(150/portTICK_PERIOD_MS); // 延遲 150 毫秒，讓出 CPU 給其他任務
  }
}



// 閒置任務，優先權 0（最低）
// 當其他任務都在等待時才會執行
static void MyIdleTask(void* pvParameters)
{
  while(1) // 無窮迴圈，任務會一直執行
  {
    Serial.println(F("Idle state")); // 印出 Idle state
    delay(50); // 延遲 50 毫秒（注意：這裡用 delay 會阻塞，但因為是 idle task 影響不大）
  }
}

