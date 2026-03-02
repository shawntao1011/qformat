#pragma once
#include <chrono>
#include <cstdint>

namespace qformat::time {

    // kdb+/q timestamp epoch: 2000-01-01T00:00:00Z
    inline constexpr std::int64_t Q_EPOCH_OFFSET_NS = 946684800000000000LL;

    inline std::int64_t unix_ns(std::chrono::system_clock::time_point tp) {
        using namespace std::chrono;
        return duration_cast<nanoseconds>(tp.time_since_epoch()).count();
    }

    inline std::int64_t q_timestamp_ns_from_unix_ns(std::int64_t unix_ns_value) {
        return unix_ns_value - Q_EPOCH_OFFSET_NS;
    }

    inline std::int64_t unix_ns_from_q_timestamp_ns(std::int64_t q_ns_value) {
        return q_ns_value + Q_EPOCH_OFFSET_NS;
    }

    inline std::int64_t q_timestamp_ns(std::chrono::system_clock::time_point tp) {
        return q_timestamp_ns_from_unix_ns(unix_ns(tp));
    }

} // namespace qformat::time