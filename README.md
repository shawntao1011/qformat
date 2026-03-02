# qformat

`qformat` is a modern C++ library that implements the binary formats used by kdb+/q.

It provides a clean, standalone implementation of:

- q IPC wire protocol
- q table serialization
- (planned) on-disk storage formats
- (planned) splayed/partitioned database writers
- (planned) symbol file `sym` handling

The goal of `qformat` is to provide a standalone implementation of q binary formats,
so that encoding, decoding, and on-disk writes can be performed without routing
through the q runtime.

---

## Attentions:

### Epoch semantics (important)
kdb+/q `timestamp` values are **nanoseconds since 2000-01-01T00:00:00Z** (q epoch), not Unix epoch (1970-01-01).

This project now follows that rule consistently:
- C++ API (`QType::TimestampNs`, `QFORMAT_QIPC_COL_TSNS`) encodes `std::chrono::system_clock::time_point` as q-epoch ns.
- C API supports both explicit timestamp encodings:
    - `QFORMAT_QIPC_C_TS_Q_NS`: input is already q-epoch ns.
    - `QFORMAT_QIPC_C_TS_UNIX_NS`: input is Unix ns and will be converted to q-epoch ns.

Shared conversion helpers live in `qformat::time` (`include/qformat/time.hpp`).

---

## Current Features

1. Encode q tables from C++ structs
    - Encode q IPC messages
    - Column specification via macros
    - Full IPC message output (8-byte header + payload)

Example:

```cpp
struct BasicQuoteRow {
  std::string sym;
  std::chrono::system_clock::time_point time;
  double cur{};
  std::int64_t volume{};
};

static inline const std::array<qbin::ColumnSpec<BasicQuoteRow>, 4> BASICQOT_COLS = {{
  QBIN_COL_SYM  (BasicQuoteRow, "sym",    sym),
  QBIN_COL_TSNS (BasicQuoteRow, "time",   time),
  QBIN_COL_F64  (BasicQuoteRow, "cur",    cur),
  QBIN_COL_I64  (BasicQuoteRow, "volume", volume),
}};

std::vector<std::uint8_t> bytes =
  qbin::encode_table_ipc(rows, BASICQOT_COLS);
```

## Build

```bash
cmake -S . -B build
cmake --build build
```