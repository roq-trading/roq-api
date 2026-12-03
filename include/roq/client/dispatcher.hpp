/* Copyright (c) 2017-2026, Hans Erik Thrane */

#pragma once

#include "roq/compat.hpp"

#include <string_view>

#include "roq/api.hpp"

#include "roq/trace_info.hpp"

#include "roq/client/custom_message.hpp"

namespace roq {
namespace client {

//! Dispatch interface used to manage client requests
/*!
 * The implementation can throw if the request
 * is invalid or if the environment is known to
 * not be in a good state. For example, if a
 * connection is not yet established.
 *
 * It is implementation specific if the request
 * is handled synchronously or asynchronously.
 */
struct ROQ_PUBLIC Dispatcher {
  virtual ~Dispatcher() = default;

  virtual void stop() = 0;

  //! Control
  virtual void operator()(ControlAck const &, uint8_t source) = 0;
  virtual void operator()(ServiceUpdate const &) = 0;
  virtual void operator()(StrategyUpdate const &) = 0;
  virtual void operator()(LegsUpdate const &) = 0;

  //! Dynamic market data subscription
  virtual void operator()(Subscribe const &, uint8_t source) = 0;

  //! Place a new order
  virtual void operator()(CreateOrder const &, uint8_t source, Batch = {}) = 0;

  //! Modify an existing order
  virtual void operator()(ModifyOrder const &, uint8_t source, Batch = {}) = 0;

  //! Cancel an existing order
  virtual void operator()(CancelOrder const &, uint8_t source, Batch = {}) = 0;

  //! Cancel all orders
  virtual void operator()(CancelAllOrders const &, uint8_t source) = 0;

  //! Update custom metrics
  virtual void operator()(CustomMetrics const &, uint8_t source) = 0;

  //! Update custom matrix
  virtual void operator()(CustomMatrix const &, uint8_t source) = 0;

  //! Update a portfolio (position manager, only)  !!! EXPERIMENTAL !!!
  virtual void operator()(Portfolio const &, uint8_t source) = 0;

  //! Update risk limits (risk manager, only)  !!! EXPERIMENTAL !!!
  virtual void operator()(RiskLimits const &, uint8_t source) = 0;

  //! Cancel all orders (broadcast, returns number of *failed* requests)
  virtual uint8_t operator()(CancelAllOrders const &) = 0;

  //! Update quotes
  virtual void operator()(MassQuote const &, uint8_t source) = 0;

  //! Cancel quotes
  virtual void operator()(CancelQuotes const &, uint8_t source) = 0;

  //! Useful to communicate between threads
  virtual void operator()(CustomMessage const &) = 0;

  //! Make it possible to populate origin_create_time and receive_time for external events
  template <typename Callback>
  void create_trace_info(Callback callback) {
    TimeSetter time_setter{*this};
    callback(static_cast<TraceInfo const &>(time_setter));
  }

  //! Pre-compute a gateway's external_order_id
  virtual std::string_view compute_external_order_id(CreateOrder const &, uint8_t source) = 0;

 protected:
  virtual TraceInfo create_trace_info() = 0;
  virtual void release_trace_info() = 0;

  struct TimeSetter final {
    explicit TimeSetter(Dispatcher &dispatcher) : dispatcher_{dispatcher}, trace_info_{dispatcher_.create_trace_info()} {}

    ~TimeSetter() {
      try {
        dispatcher_.release_trace_info();
      } catch (...) {
      }
    }

    operator TraceInfo const &() const { return trace_info_; }

   private:
    Dispatcher &dispatcher_;
    TraceInfo trace_info_;
  };
};

}  // namespace client
}  // namespace roq
