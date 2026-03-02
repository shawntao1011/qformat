#pragma once
#include <stdint.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

// C ABI for qipc encoding (for POD/C structs).

typedef enum qformat_qipc_ctype {
    QFORMAT_QIPC_C_SYM          = 1, // field is `const char*`
    QFORMAT_QIPC_C_TS_Q_NS      = 2, // field is `int64_t` q timestamp ns (since 2000-01-01)
    QFORMAT_QIPC_C_F64          = 3, // field is `double`
    QFORMAT_QIPC_C_I64          = 4, // field is `int64_t`
    QFORMAT_QIPC_C_I32          = 5,  // field is `int32_t`
} qformat_qipc_ctype_t;

typedef struct qformat_qipc_colspec_c {
    const char* name;
    qformat_qipc_ctype_t type;
    uint32_t offset;   // offsetof(Row, field)
} qformat_qipc_colspec_c_t;

// Encodes a q IPC table (xT) from an array of C rows.
// Output bytes are stored in a thread_local buffer owned by the library.
// The returned pointer remains valid until the next call on the same thread.
int qformat_qipc_encode_table_c(
    const void* rows,
    uint32_t row_size,
    uint32_t nrows,
    const qformat_qipc_colspec_c_t* cols,
    uint32_t ncols,
    const uint8_t** out_bytes,
    uint32_t* out_len);

#ifdef __cplusplus
}
#endif
