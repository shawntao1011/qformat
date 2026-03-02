#pragma once
#include <variant>
#include <string>
#include <chrono>
#include <cstdint>

#include "qformat/qipc/types.hpp"

namespace qformat::qipc {

template <class Row>
struct ColumnSpec {
    using SymMember  = std::string Row::*;
    using TsMember   = std::chrono::system_clock::time_point Row::*;
    using F64Member  = double Row::*;
    using I64Member  = std::int64_t Row::*;
    using I32Member  = std::int32_t Row::*;

    const char* name;
    QType type;

    std::variant<SymMember, TsMember, F64Member, I64Member, I32Member> member;

    SymMember sym_member() const { return std::get<SymMember>(member); }
    TsMember  ts_member()  const { return std::get<TsMember>(member); }
    F64Member f64_member() const { return std::get<F64Member>(member); }
    I64Member i64_member() const { return std::get<I64Member>(member); }
    I32Member i32_member() const { return std::get<I32Member>(member); }
};

// Macro helpers
#define QFORMAT_QIPC_COL_SYM(RowT, colname, member) \
    ::qformat::qipc::ColumnSpec<RowT>{ colname, ::qformat::qipc::QType::Sym, \
      ::qformat::qipc::ColumnSpec<RowT>::SymMember{ &RowT::member } }

#define QFORMAT_QIPC_COL_TSNS(RowT, colname, member) \
    ::qformat::qipc::ColumnSpec<RowT>{ colname, ::qformat::qipc::QType::TimestampNs, \
      ::qformat::qipc::ColumnSpec<RowT>::TsMember{ &RowT::member } }

#define QFORMAT_QIPC_COL_F64(RowT, colname, member) \
    ::qformat::qipc::ColumnSpec<RowT>{ colname, ::qformat::qipc::QType::Float64, \
      ::qformat::qipc::ColumnSpec<RowT>::F64Member{ &RowT::member } }

#define QFORMAT_QIPC_COL_I64(RowT, colname, member) \
    ::qformat::qipc::ColumnSpec<RowT>{ colname, ::qformat::qipc::QType::Int64, \
      ::qformat::qipc::ColumnSpec<RowT>::I64Member{ &RowT::member } }

#define QFORMAT_QIPC_COL_I32(RowT, colname, member) \
    ::qformat::qipc::ColumnSpec<RowT>{ colname, ::qformat::qipc::QType::Int32, \
      ::qformat::qipc::ColumnSpec<RowT>::I32Member{ &RowT::member } }

} // namespace qformat::qipc
