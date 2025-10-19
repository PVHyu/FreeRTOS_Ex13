  /* The periods assigned to the one-shot and auto-reload timers respectively. */
  #include <Arduino.h>
  #include "freertos/FreeRTOS.h"   // Phải đứng đầu tiên trong các include của FreeRTOS
  #include "freertos/task.h"
  #include "freertos/timers.h"
  #include <HardwareSerial.h>
  

  #define mainONE_SHOT_TIMER_PERIOD       ( pdMS_TO_TICKS( 5000UL ) )
  #define mainAUTO_RELOAD_TIMER_PERIOD    ( pdMS_TO_TICKS( 500UL ) )

  /*-----------------------------------------------------------*/

  /*
  * The callback functions used by the one-shot and auto-reload timers
  * respectively.
  */
  static void prvOneShotTimerCallback( TimerHandle_t xTimer);
  static void prvAutoReloadTimerCallback( TimerHandle_t xTimer );

  /*-----------------------------------------------------------*/

  void setup()
  {
      Serial.begin(9600);
      static TimerHandle_t xAutoReloadTimer = NULL;
      static TimerHandle_t xOneShotTimer = NULL;
      //TimerHandle_t xAutoReloadTimer, xOneShotTimer;
      BaseType_t  xTimer1Started;
      BaseType_t  xTimer2Started;

      /* Create the one shot software timer, storing the handle to the created
      * software timer in xOneShotTimer. */
      xOneShotTimer = xTimerCreate( "OneShot",                 
                                    mainONE_SHOT_TIMER_PERIOD, 
                                    pdFALSE,                               
                                    (void *)0,                         
                                    prvOneShotTimerCallback  ); 

      /* Create the auto-reload software timer, storing the handle to the created
      * software timer in xAutoReloadTimer. */
      xAutoReloadTimer = xTimerCreate( "AutoReload",                 /* Text name for the software timer - not used by FreeRTOS. */
                                      mainAUTO_RELOAD_TIMER_PERIOD, /* The software timer's period in ticks. */
                                      pdTRUE,                       /* Set uxAutoRealod to pdTRUE to create an auto-reload software timer. */
                                      (void *)1,                            /* This example does not use the timer id. */
                                      prvAutoReloadTimerCallback ); /* The callback function to be used by the software timer being created. */

      /* Check the timers were created. */
      //if( ( xOneShotTimer != NULL ) && ( xAutoReloadTimer != NULL ) )
      //{
          /* Start the software timers, using a block time of 0 (no block time).
          * The scheduler has not been started yet so any block time specified here
          * would be ignored anyway. */
          xTimer1Started = xTimerStart( xOneShotTimer, portMAX_DELAY );
          xTimer2Started = xTimerStart( xAutoReloadTimer, portMAX_DELAY);

          /* The implementation of xTimerStart() uses the timer command queue, and
          * xTimerStart() will fail if the timer command queue gets full.  The timer
          * service task does not get created until the scheduler is started, so all
          * commands sent to the command queue will stay in the queue until after
          * the scheduler has been started.  Check both calls to xTimerStart()
          * passed. */
          

      //}

      /* If the scheduler was started then the following line should never be
      * reached because vTaskStartScheduler() will only return if there was not
      * enough FreeRTOS heap memory available to create the Idle and (if configured)
      * Timer tasks.  Heap management, and techniques for trapping heap exhaustion,
      * are described in the book text. */
      for( ; ; )
      {
      }

      
  }
  /*-----------------------------------------------------------*/

  void prvOneShotTimerCallback( TimerHandle_t xTimer1 )
  {
      static TickType_t xTimeNow;    
      Serial.print( "One-shot timer callback executing ");
      xTimeNow = xTaskGetTickCount();
      Serial.println(xTimeNow);
  } 
  /*-----------------------------------------------------------*/

  void prvAutoReloadTimerCallback( TimerHandle_t xTimer2 )
  {
      static TickType_t xTimeNow;    
      Serial.print( "Auto-reload timer callback executing ");
      xTimeNow = xTaskGetTickCount();
      Serial.println(xTimeNow );
  }


  void loop() {
    // put your main code here, to run repeatedly:

  }
