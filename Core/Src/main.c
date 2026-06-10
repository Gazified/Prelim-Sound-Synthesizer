/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include <stdint.h>
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */

// -----------------------------------------------
// GLOBAL VARIABLES
// -----------------------------------------------

// 'period' controls the pitch of the tone.
// It is measured in MICROSECONDS (us).
//   Smaller value = faster toggling = higher pitch
//   Larger value  = slower toggling = lower pitch
// We keep it clamped between 100 us and 10,000 us.
// Starting at 2000 us = 500 Hz (a comfortable mid-range tone).
volatile unsigned int period = 2000;

// These remember the button states from the PREVIOUS
// loop cycle. We use them to detect a FRESH press
// (the moment the button goes from not-pressed to pressed).
// Without this, one press would instantly max/min out the pitch.
volatile uint8_t prev_sw1 = 0;
volatile uint8_t prev_sw3 = 0;

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
/* USER CODE BEGIN PFP */

// These are "forward declarations" — they tell the compiler
// that these functions exist somewhere in this file,
// even before it actually reaches their code below.
void delay_us(uint32_t us);
void play_tone(unsigned int duration_ms);
void update_buttons(void);

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  /* USER CODE BEGIN 2 */

  // -----------------------------------------------
  // INITIALIZE DWT CYCLE COUNTER
  // -----------------------------------------------
  // DWT = Data Watchpoint and Trace unit.
  // Think of it as a very fast built-in stopwatch
  // that counts every single CPU clock tick.
  // At 168 MHz, that is 168 million ticks per second.
  // We use it to implement our delay_us() function.

  // Step 1: Enable the trace system so DWT is accessible
  CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk;

  // Step 2: Reset the counter to 0 (start fresh)
  DWT->CYCCNT = 0;

  // Step 3: Start the counter — it now counts clock ticks continuously
  DWT->CTRL |= DWT_CTRL_CYCCNTENA_Msk;

  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    // This is the heart of the program.
    // Every single loop cycle, we check the buttons
    // and respond instantly.
    update_buttons();

    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
  }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Configure the main internal regulator output voltage
  */
  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI;
  RCC_OscInitStruct.PLL.PLLM = 16;
  RCC_OscInitStruct.PLL.PLLN = 336;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
  RCC_OscInitStruct.PLL.PLLQ = 4;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV4;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV2;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_5) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};
  /* USER CODE BEGIN MX_GPIO_Init_1 */

  /* USER CODE END MX_GPIO_Init_1 */

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOH_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(AUDIO_GPIO_Port, AUDIO_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pins : SW1_Pin SW2_Pin SW3_Pin */
  GPIO_InitStruct.Pin = SW1_Pin|SW2_Pin|SW3_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /*Configure GPIO pin : AUDIO_Pin */
  GPIO_InitStruct.Pin = AUDIO_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(AUDIO_GPIO_Port, &GPIO_InitStruct);

  /* USER CODE BEGIN MX_GPIO_Init_2 */

  /* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */

// ===============================================
// FUNCTION 1: delay_us
// -----------------------------------------------
// PURPOSE:
//   Pauses execution for exactly 'us' microseconds.
//
// HOW IT WORKS:
//   The DWT cycle counter counts up at 168 MHz.
//   We calculate how many ticks equal the requested
//   time, then spin in a loop until that many ticks
//   have passed.
//
// EXAMPLE:
//   delay_us(1000) waits exactly 1 millisecond.
//   delay_us(500)  waits exactly 0.5 milliseconds.
// ===============================================
void delay_us(uint32_t us)
{
  // HAL_RCC_GetHCLKFreq() returns CPU speed in Hz.
  // At 168 MHz it returns 168,000,000.
  // Dividing by 1,000,000 gives MHz = 168.
  // Multiplying by 'us' gives total ticks to wait.
  // Example: delay_us(1000) -> 1000 x 168 = 168,000 ticks
  uint32_t ticks = us * (HAL_RCC_GetHCLKFreq() / 1000000);

  // Record the cycle count RIGHT NOW as our start point.
  uint32_t start = DWT->CYCCNT;

  // Spin here doing nothing until enough ticks have passed.
  // The subtraction handles the case where CYCCNT wraps
  // around back to zero (overflow) — math still works.
  while ((DWT->CYCCNT - start) < ticks)
  {
    // Intentionally empty — just waiting
  }
}


// ===============================================
// FUNCTION 2: play_tone
// -----------------------------------------------
// PURPOSE:
//   Makes the speaker emit a tone for a given duration.
//
// PARAMETER:
//   duration_ms = how long to play the sound in
//                 milliseconds. Example: 100 = 0.1 sec.
//
// HOW IT WORKS:
//   A square wave is created by rapidly toggling the
//   AUDIO (PA3) pin HIGH then LOW repeatedly.
//   The speed of toggling determines the frequency (pitch).
//
//   One full wave cycle = toggle HIGH + toggle LOW.
//   Each half of the cycle lasts (period / 2) microseconds.
//
//   We calculate how many toggles fit into duration_ms,
//   then loop exactly that many times.
//
// EXAMPLE with period = 2000 us:
//   half_period = 1000 us
//   For 100ms: (100 x 1000) / 1000 = 100 toggles
//   Frequency = 1,000,000 / 2000 = 500 Hz
// ===============================================
void play_tone(unsigned int duration_ms)
{
  // Half the period = time the pin stays HIGH or LOW per toggle
  unsigned int half_period = period / 2;

  // Total time in microseconds = duration_ms x 1000
  // Each toggle takes half_period microseconds
  // Total toggles = total_time_us / half_period
  unsigned int num_toggles = (duration_ms * 1000) / half_period;

  for (unsigned int i = 0; i < num_toggles; i++)
  {
    // Toggle: if HIGH it goes LOW, if LOW it goes HIGH.
    // This creates the square wave that drives the transistor
    // Base, which in turn switches current through the piezo buzzer.
    HAL_GPIO_TogglePin(AUDIO_GPIO_Port, AUDIO_Pin);

    // Wait for half a period before the next toggle.
    // This delay controls how fast we toggle = the frequency.
    delay_us(half_period);
  }

  // After playing, force the AUDIO pin LOW.
  // This ensures the transistor is OFF and speaker is silent
  // between calls to play_tone().
  HAL_GPIO_WritePin(AUDIO_GPIO_Port, AUDIO_Pin, GPIO_PIN_RESET);
}


// ===============================================
// FUNCTION 3: update_buttons
// -----------------------------------------------
// PURPOSE:
//   Reads the state of all three switches and
//   responds to each one appropriately.
//
// HOW IT WORKS:
//
//   STEP 1 - Read all buttons right now.
//     GPIO_PIN_RESET = pin is at 0V  = button IS pressed
//     GPIO_PIN_SET   = pin is at 3.3V = button NOT pressed
//     We convert to: 1 = pressed, 0 = not pressed
//     (easier to think about this way)
//
//   STEP 2 - SW1: Frequency UP (pitch rises).
//     We only act when SW1 is pressed NOW but was NOT
//     pressed last time. This is called "edge detection"
//     and it prevents one press from maxing out instantly.
//     Each fresh press decreases period by 100 us.
//     Minimum clamped at 100 us (= 10,000 Hz).
//
//   STEP 3 - SW3: Frequency DOWN (pitch lowers).
//     Same edge detection logic as SW1.
//     Each fresh press increases period by 100 us.
//     Maximum clamped at 10,000 us (= 100 Hz).
//
//   STEP 4 - Save current SW1 and SW3 states.
//     These become "previous" states on the next call.
//     This is what makes edge detection work over time.
//
//   STEP 5 - SW2: PLAY.
//     No edge detection needed — while SW2 is held down,
//     we keep calling play_tone() for 100ms bursts.
//     The main while(1) loop calls this function again
//     and again so the sound is continuous while held.
// ===============================================
void update_buttons(void)
{
  // ---- STEP 1: Read all button states right now ----

  // Read PA0 (SW1). Result: 1 if pressed, 0 if not.
  uint8_t sw1_pressed = (HAL_GPIO_ReadPin(SW1_GPIO_Port, SW1_Pin) == GPIO_PIN_RESET) ? 1 : 0;

  // Read PA1 (SW2). Result: 1 if pressed, 0 if not.
  uint8_t sw2_pressed = (HAL_GPIO_ReadPin(SW2_GPIO_Port, SW2_Pin) == GPIO_PIN_RESET) ? 1 : 0;

  // Read PA2 (SW3). Result: 1 if pressed, 0 if not.
  uint8_t sw3_pressed = (HAL_GPIO_ReadPin(SW3_GPIO_Port, SW3_Pin) == GPIO_PIN_RESET) ? 1 : 0;


  // ---- STEP 2: Handle SW1 - Frequency UP ----

  // Condition: SW1 is pressed NOW AND was NOT pressed before.
  // This detects only the leading edge (moment of press).
  if (sw1_pressed && !prev_sw1)
  {
    // Decrease period = increase frequency = higher pitch
    if (period > 200)
    {
      period -= 100;   // Safe to subtract 100
    }
    else
    {
      period = 100;    // Clamp to minimum (100 us = 10,000 Hz)
    }
  }


  // ---- STEP 3: Handle SW3 - Frequency DOWN ----

  // Same edge detection as SW1.
  if (sw3_pressed && !prev_sw3)
  {
    // Increase period = decrease frequency = lower pitch
    if (period < 9900)
    {
      period += 100;   // Safe to add 100
    }
    else
    {
      period = 10000;  // Clamp to maximum (10,000 us = 100 Hz)
    }
  }


  // ---- STEP 4: Save current states for next call ----

  // Next time update_buttons() runs, these become the
  // "previous" states to compare against for edge detection.
  prev_sw1 = sw1_pressed;
  prev_sw3 = sw3_pressed;


  // ---- STEP 5: Handle SW2 - PLAY ----

  // While SW2 is held down, play a 100ms burst of tone.
  // The main while(1) loop calls update_buttons() repeatedly
  // so this keeps firing as long as SW2 stays pressed,
  // making the sound feel continuous to the listener.
  if (sw2_pressed)
  {
    play_tone(100);
  }
}

/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}
#ifdef USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  * where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
