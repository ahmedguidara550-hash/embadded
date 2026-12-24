#ifndef HAL_STATUS_H
#define HAL_STATUS_H

/* Result codes used by the new Month 3 code. */
typedef enum {
    HAL_OK = 0,
    HAL_ERR_PARAM,      /* bad argument */
    HAL_ERR_BUSY,       /* resource already in use */
    HAL_ERR_TIMEOUT     /* the hardware did not answer in time */
} hal_status_t;

#endif /* HAL_STATUS_H */