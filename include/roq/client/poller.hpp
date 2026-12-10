/* Copyright (c) 2017-2027, Hans Erik Thrane */

#pragma once

#include "roq/compat.hpp"

#include <string_view>

#include "roq/api.hpp"

#include "roq/metrics/writer.hpp"

namespace roq {
namespace client {

struct ROQ_PUBLIC Poller {
  struct ROQ_PUBLIC Handler {
    // host
    virtual void operator()(Event<Start> const &) {}
    virtual void operator()(Event<Stop> const &) {}

    // connection
    virtual void operator()(Event<Connected> const &) {}
    virtual void operator()(Event<Disconnected> const &) {}

    // batch
    virtual void operator()(Event<BatchBegin> const &) {}
    virtual void operator()(Event<BatchEnd> const &) {}

    // control
    virtual void operator()(Event<Control> const &) {}

    // download
    virtual void operator()(Event<DownloadBegin> const &) {}
    virtual void operator()(Event<DownloadEnd> const &) {}
    virtual void operator()(Event<Ready> const &) {}

    // config
    virtual void operator()(Event<GatewaySettings> const &) {}

    // stream
    virtual void operator()(Event<StreamStatus> const &) {}
    virtual void operator()(Event<ExternalLatency> const &) {}
    virtual void operator()(Event<RateLimitsUpdate> const &) {}
    virtual void operator()(Event<RateLimitTrigger> const &) {}

    // service
    virtual void operator()(Event<GatewayStatus> const &) {}

    // session
    virtual void operator()(Event<MarketSegmentStatus> const &) {}

    // market data
    virtual void operator()(Event<ReferenceData> const &) {}
    virtual void operator()(Event<MarketStatus> const &) {}
    virtual void operator()(Event<TopOfBook> const &) {}
    virtual void operator()(Event<MarketByPriceUpdate> const &) {}
    virtual void operator()(Event<MarketByOrderUpdate> const &) {}
    virtual void operator()(Event<TradeSummary> const &) {}
    virtual void operator()(Event<StatisticsUpdate> const &) {}
    virtual void operator()(Event<TimeSeriesUpdate> const &) {}

    // order management
    virtual void operator()(Event<CancelAllOrdersAck> const &) {}
    virtual void operator()(Event<OrderAck> const &) {}
    virtual void operator()(Event<OrderUpdate> const &) {}
    virtual void operator()(Event<TradeUpdate> const &) {}

    // account management (exchange)
    virtual void operator()(Event<PositionUpdate> const &) {}
    virtual void operator()(Event<FundsUpdate> const &) {}

    // broadcast
    virtual void operator()(Event<CustomMetricsUpdate> const &) {}
    virtual void operator()(Event<CustomMatrixUpdate> const &) {}

    // parameters
    virtual void operator()(Event<ParametersUpdate> const &) {}

    // position manager (service)
    virtual void operator()(Event<PortfolioUpdate> const &) {}

    // risk managemenet
    virtual void operator()(Event<RiskLimitsUpdate> const &) {}

    // market making
    virtual void operator()(Event<MassQuoteAck> const &) {}
    virtual void operator()(Event<CancelQuotesAck> const &) {}

    // metrics
    virtual void operator()(metrics::Writer &) const {}
  };

  virtual ~Poller() = default;

  //! Start
  virtual void start() = 0;

  //! Stop
  virtual void stop() = 0;

  //! Dispatch pending messages
  virtual bool dispatch(Handler &) = 0;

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

  //! Pre-compute a gateway's external_order_id
  virtual std::string_view compute_external_order_id(CreateOrder const &, uint8_t source) = 0;
};

}  // namespace client
}  // namespace roq
