#define configUSE_PREEMPTION                      1
#define configCPU_CLOCK_HZ                        168000000UL
#define configTICK_RATE_HZ                        1000U
#define configMAX_PRIORITIES                      8
#define configMINIMAL_STACK_SIZE                  128    /* in WORDS */
#define configTOTAL_HEAP_SIZE                     ((size_t)(40U * 1024U))
#define configCHECK_FOR_STACK_OVERFLOW            2
#define configUSE_MALLOC_FAILED_HOOK              1
#define configLIBRARY_MAX_SYSCALL_INTERRUPT_PRIORITY 5
#define vPortSVCHandler                           SVC_Handler
#define xPortPendSVHandler                        PendSV_Handler
#define xPortSysTickHandler                       SysTick_Handler
