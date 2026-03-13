
#ifndef __COMMON_H
#define __COMMON_H

#include &lt;stdint.h&gt;
#include &lt;stdbool.h&gt;
#include &lt;stddef.h&gt;

typedef enum {
    ERR_OK = 0,
    ERR_HW_INIT,
    ERR_PARAM_INVALID,
    ERR_NULL_PTR,
    ERR_BUS_BUSY,
    ERR_TIMEOUT,
    ERR_I2C_NACK,
    ERR_UART_ERROR,
    ERR_OUT_OF_RANGE
} err_code_t;

#define COMMON_FALSE          0
#define COMMON_TRUE           1

#define COMMON_DISABLE        0
#define COMMON_ENABLE         1

#define COMMON_LOW            0
#define COMMON_HIGH           1

#define COMMON_MIN(a, b)      ((a) &lt; (b) ? (a) : (b))
#define COMMON_MAX(a, b)      ((a) &gt; (b) ? (a) : (b))
#define COMMON_CLAMP(val, min, max)  ((val) &lt; (min) ? (min) : ((val) &gt; (max) ? (max) : (val)))

#define COMMON_UNUSED(x)      (void)(x)

#define COMMON_ARRAY_SIZE(arr)  (sizeof(arr) / sizeof((arr)[0]))

#endif

