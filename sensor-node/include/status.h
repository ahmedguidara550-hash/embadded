#ifndef STATUS_H
#define STATUS_H

/* Result codes used by the new Month 3 code. */
typedef enum {
    OK = 0,
    ERR_PARAM,      /* bad argument */
    ERR_BUSY,       /* resource already in use */
    ERR_TIMEOUT     /* the hardware did not answer in time */
} status_t;

#endif /* STATUS_H */